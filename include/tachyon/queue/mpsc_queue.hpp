#pragma once
// MpscQueue: unbounded Multi-Producer Single-Consumer queue (Dmitry Vyukov).
//
// A linked list. tail_ is the consumer's end; head_ is where producers add.
// push() is two steps:
//   1. prev = head_.exchange(node)   // I am the new last node (one atomic op)
//   2. prev->next = node             // link the old last node to me
// Between step 1 and step 2 the list is "broken": the consumer may see
// next == nullptr even though more nodes exist. try_pop() then simply returns
// false ("nothing ready yet") and the consumer tries again later. No crash.
//
// The list always starts with one "dummy" node. The value of the node after
// the dummy is the next item; after popping, that node becomes the new dummy.
#include <atomic>
#include <new>
#include <utility>

#include "tachyon/core/cache_line.hpp"

namespace tachyon {

template <typename T>
class MpscQueue {
    struct Node {
        std::atomic<Node*> next{nullptr};
        alignas(T) unsigned char storage[sizeof(T)];
        T* value() noexcept { return std::launder(reinterpret_cast<T*>(storage)); }
    };

public:
    MpscQueue() {
        Node* dummy = new Node;
        head_.store(dummy, std::memory_order_relaxed);
        tail_ = dummy;
    }

    ~MpscQueue() {
        T tmp;
        while (try_pop(tmp)) {
        }
        delete tail_;  // the last dummy (its value is already destroyed)
    }

    // Any thread. Never fails, never waits for other producers.
    template <typename U>
    void push(U&& v) {
        Node* n = new Node;
        ::new (n->storage) T(std::forward<U>(v));
        // acq_rel: release publishes our node's value; acquire makes the
        // previous node (written by another producer) safe to touch.
        Node* prev = head_.exchange(n, std::memory_order_acq_rel);
        // release: the consumer's acquire load of next sees the value.
        prev->next.store(n, std::memory_order_release);
    }

    // Consumer thread only. False if empty (or a producer is mid-push).
    bool try_pop(T& out) {
        Node* tail = tail_;
        // acquire: pairs with the producer's release store of next.
        Node* next = tail->next.load(std::memory_order_acquire);
        if (next == nullptr)
            return false;
        out = std::move(*next->value());
        next->value()->~T();  // next is now the dummy: its value is gone
        tail_ = next;
        delete tail;
        return true;
    }

    // Consumer thread only. True if nothing is ready to pop.
    bool empty() const noexcept { return tail_->next.load(std::memory_order_acquire) == nullptr; }

private:
    alignas(kCacheLine) std::atomic<Node*> head_;  // producers fight here
    alignas(kCacheLine) Node* tail_;               // consumer only
};

}  // namespace tachyon
