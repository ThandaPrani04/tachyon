# Contributing

## Build and test

```bash
scripts/setup_wsl.sh      # once: compilers, CMake, Ninja, test libraries
scripts/test.sh debug     # configure, build and run the tests
scripts/format.sh         # format all C++ files
```

## Commits

- One idea per commit, using [Conventional Commits](https://www.conventionalcommits.org):
  `feat:`, `fix:`, `test:`, `bench:`, `docs:`, `refactor:`, `build:`, `ci:`, `chore:`,
  with a scope where it helps, e.g. `feat(queue): add bounded SPSC ring buffer`.
- A bug fix starts with a failing test (`test: reproduce ...`), then the fix.
- A "faster" change comes with a benchmark showing before and after.

## Branches and merging

- One branch per milestone, e.g. `step/07-spsc-v1`.
- Merged into `main` with a normal merge (not squash), so every small commit
  stays visible in the history.
- Nothing merges red: build, tests, sanitizers and the format check must pass.

## Code style

- C++20, `namespace tachyon`, headers in `include/tachyon/<area>/`, `.cpp` files in `src/<area>/`.
- `snake_case` files, functions and variables; `PascalCase` types; members end with `_`;
  constants are `kName`.
- Memory orders are always written out (`std::memory_order_acquire`) with a short
  comment saying why.
- Warnings are errors. Formatting is `clang-format` (see `.clang-format`).
