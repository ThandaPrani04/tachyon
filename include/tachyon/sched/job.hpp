#pragma once
// Job: a move-only "box" that holds any callable, like std::function<void()>.
//
// Small-buffer optimization (SBO): if the lambda is small (<= 48 bytes), it is
// stored inside the Job itself, so making a Job does NOT call new.
// Example:  int x = 5;  tachyon::Job j([x] { use(x); });   // fits inline, no new
//           std::array<char, 200> big{};  tachyon::Job k([big] {});  // goes on the heap
#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>

namespace tachyon {

class Job {
public:
    static constexpr std::size_t kInlineSize = 48;

    Job() noexcept = default;

    template <typename F, typename = std::enable_if_t<!std::is_same_v<std::decay_t<F>, Job>>>
    Job(F&& f) {  // NOLINT: implicit on purpose, so pool.submit([]{...}) works
        using Fn = std::decay_t<F>;
        if constexpr (fits_inline<Fn>()) {
            ::new (static_cast<void*>(buf_)) Fn(std::forward<F>(f));
            vt_ = &kInlineVTable<Fn>;
        } else {
            ::new (static_cast<void*>(buf_)) Fn*(new Fn(std::forward<F>(f)));
            vt_ = &kHeapVTable<Fn>;
        }
    }

    Job(Job&& o) noexcept : vt_(o.vt_) {
        if (vt_ != nullptr)
            vt_->move(buf_, o.buf_);
        o.vt_ = nullptr;
    }

    Job& operator=(Job&& o) noexcept {
        if (this != &o) {
            reset();
            vt_ = o.vt_;
            if (vt_ != nullptr)
                vt_->move(buf_, o.buf_);
            o.vt_ = nullptr;
        }
        return *this;
    }

    Job(const Job&) = delete;
    Job& operator=(const Job&) = delete;
    ~Job() { reset(); }

    void operator()() { vt_->call(buf_); }
    explicit operator bool() const noexcept { return vt_ != nullptr; }
    bool is_inline() const noexcept { return vt_ != nullptr && vt_->is_inline; }

private:
    // A hand-written "virtual table": one set of function pointers per type.
    struct VTable {
        void (*call)(void*);
        void (*move)(void* dst, void* src) noexcept;  // move src into dst, destroy src
        void (*destroy)(void*) noexcept;
        bool is_inline;
    };

    template <typename Fn>
    static constexpr bool fits_inline() {
        return sizeof(Fn) <= kInlineSize && alignof(Fn) <= alignof(std::max_align_t) &&
               std::is_nothrow_move_constructible_v<Fn>;
    }

    template <typename Fn>
    static Fn* as(void* p) noexcept {
        return std::launder(static_cast<Fn*>(p));
    }

    template <typename Fn>
    static constexpr VTable kInlineVTable{[](void* p) { (*as<Fn>(p))(); },
                                          [](void* dst, void* src) noexcept {
                                              ::new (dst) Fn(std::move(*as<Fn>(src)));
                                              as<Fn>(src)->~Fn();
                                          },
                                          [](void* p) noexcept { as<Fn>(p)->~Fn(); }, true};

    template <typename Fn>
    static constexpr VTable kHeapVTable{
        [](void* p) { (**as<Fn*>(p))(); },
        [](void* dst, void* src) noexcept { ::new (dst) Fn*(*as<Fn*>(src)); },
        [](void* p) noexcept { delete *as<Fn*>(p); }, false};

    void reset() noexcept {
        if (vt_ != nullptr)
            vt_->destroy(buf_);
        vt_ = nullptr;
    }

    alignas(std::max_align_t) unsigned char buf_[kInlineSize];
    const VTable* vt_ = nullptr;
};

}  // namespace tachyon
