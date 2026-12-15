# Contributing to Modern C++ Design Patterns

Thank you for your interest in contributing! This repository is a structured, compilable catalog of GoF design patterns implemented in Modern C++ across multiple architectural approaches, complete with unit tests and performance benchmarks.

## Ways to Contribute

- Implement a missing GoF design pattern.
- Add a missing implementation approach to an existing pattern.
- Improve existing implementations, unit tests, or benchmarks.
- Fix bugs, compiler warnings, or portability issues across compilers (GCC, Clang, MSVC).
- Improve documentation, trade-off analyses, or benchmark tables.

> For major structural changes or proposals to modify the taxonomy of approaches, please open an issue first to discuss the design before submitting a pull request.

---

## Project Structure & Naming Conventions

All pattern directories and filenames use `snake_case`:

```text
patterns/
├── creational/
├── structural/
└── behavioral/
    └── <pattern_name>/
        ├── README.md
        ├── <pattern_name>_dynamic.hpp
        ├── <pattern_name>_static.hpp
        ├── <pattern_name>_closed_variant.hpp
        ├── <pattern_name>_open_variant.hpp
        ├── <pattern_name>_type_erasure.hpp
        ├── <pattern_name>_functional.hpp
        ├── <pattern_name>_test.cpp
        └── <pattern_name>_benchmark.cpp
```

> Note: Not every pattern requires every approach. Only include approaches that are meaningful and idiomatic for the given pattern.

### Namespaces

Every implementation must live inside the `mpatterns` root namespace using the flat pattern/approach convention:

- `mpatterns::<pattern>::dynamic`
- `mpatterns::<pattern>::policy`
- `mpatterns::<pattern>::crtp`
- `mpatterns::<pattern>::deducing_this`
- `mpatterns::<pattern>::mixin`
- `mpatterns::<pattern>::closed_variant`
- `mpatterns::<pattern>::open_variant`
- `mpatterns::<pattern>::type_erasure`
- `mpatterns::<pattern>::functional`

---

## Code Guidelines

- **Language standard:** Target **C++23** (required for features such as explicit object parameters / `deducing this`).
- **Warnings:** Code must compile cleanly without warnings under strict flags (`-Wall -Wextra -Wpedantic` on GCC/Clang, `/W4` on MSVC).
- **Modern C++ idioms:**
  - Prefer RAII, value semantics, and smart pointers (`std::unique_ptr`, `std::shared_ptr` only when ownership is genuinely shared); avoid raw owning `new`/`delete`.
  - Constrain policy-based static templates with C++20 `concepts`.
  - Mark functions `constexpr` and `noexcept` where appropriate.
- **Header-only pattern implementations:** Keep pattern implementations self-contained in `.hpp` files with `#pragma once`.
- **Consistent domain scenario:** All approaches within the same pattern should implement the same scenario so they can be compared fairly in both tests and benchmarks.
- **No I/O in pattern methods:** Avoid `std::cout` or heap-allocating log strings inside pattern operations — use the shared lightweight workload utility so benchmarks measure dispatch and abstraction overhead accurately.

---

## Testing & Benchmarking

1. **Unit tests (GoogleTest):**
   - Every pattern and approach must be covered in `<pattern_name>_test.cpp`.
   - Tests should verify both the behavioral role of the pattern (e.g., runtime switching, call ordering, state transitions) and equivalence across all approaches for the same inputs.
2. **Benchmarks (Google Benchmark):**
   - Every approach should be included in `<pattern_name>_benchmark.cpp`.
   - Use `benchmark::DoNotOptimize` / `benchmark::ClobberMemory` where needed to prevent dead-code elimination or constant folding from skewing results.
   - Always run benchmarks in **Release** mode.

---

## Documentation

When adding a new pattern or approach:

- Add or update `<pattern_name>/README.md` with a concise overview, the list of implemented approaches, their trade-offs (pros/cons), and benchmark results.
- Update the **Contents** section in the root [README.md](../README.md) if a new pattern is added.
- Register the new pattern target in the root `CMakeLists.txt`.

---

## Pull Request Workflow

1. Fork the repository and create a descriptive branch from `main` (e.g., `feat/observer-pattern`, `fix/strategy-msvc-warning`).
2. Keep pull requests focused on a single pattern, approach, or fix.
3. Build the project and verify that all unit tests pass locally.
4. Open a pull request describing:
   - What was added or changed.
   - Which compiler(s) and platform(s) you tested on.
   - Any notable design decisions or trade-offs.

---

## License

By contributing to this repository, you agree that your contributions will be licensed under the project's [MIT License](../LICENSE).
