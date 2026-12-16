# Strategy

Behavioral Design Pattern

## Intent

> Define a family of algorithms, encapsulate each one, and make them interchangeable. Strategy lets the algorithm vary independently from clients that use it.[^1]

## Possible approaches

1. **Dynamic**
2. **Static**
   - policy with concept
   - CRTP
   - deducing this
3. **Closed variant**
4. **Functional**

## Scenario

**Game engine with need of multiple graphics frameworks (OpenGL, DirectX, Vulkan) for drawing geometry.**

## Benchmarks

Measured with **Google Benchmark v1.10.0** in **Release** mode (`MSVC 14.51`, Visual Studio 18 2026, x64, C++23, 20 × 3494 MHz CPU).

### Render throughput (10,000 shapes per call)

| Approach | Wall Time | CPU Time | Throughput | vs. Dynamic (CPU) |
| :--- | ---: | ---: | ---: | ---: |
| **Dynamic** (`virtual` + `std::unique_ptr`) | 15,613 ns | 12,730 ns | 785.5 M/s | 1.00× |
| **Static — Policy** (`concept`) | 6,862 ns | 5,559 ns | 1.80 G/s | **2.29× faster** |
| **Static — CRTP** | 6,752 ns | 5,625 ns | 1.78 G/s | **2.26× faster** |
| **Static — Deducing `this`** (C++23) | 6,862 ns | 5,999 ns | 1.67 G/s | **2.12× faster** |
| **Closed variant** (`std::variant` + hoisted `std::visit`) | 6,032 ns | 4,883 ns | 2.05 G/s | **2.61× faster** |
| **Functional** (`std::move_only_function`, C++23) | 15,287 ns | 13,253 ns | 754.5 M/s | 0.96× |

### Runtime strategy switch + render (64 shapes per call)

| Approach | Wall Time | CPU Time | vs. Dynamic (CPU) |
| :--- | ---: | ---: | ---: |
| **Dynamic** (`std::make_unique` + `change_strategy`) | 201 ns | 173 ns | 1.00× |
| **Functional** (`std::move_only_function` SBO + `change_strategy`) | 108 ns | 87.9 ns | **1.97× faster** |
| **Closed variant** (`std::variant` on stack + `change_strategy`) | 43.2 ns | 37.6 ns | **4.60× faster** |

### Key takeaways

- **Static approaches (`policy`, `crtp`, `deducing_this`)** deliver ~2.1–2.3× higher rendering throughput than `dynamic` because the compiler inlines and optimizes the inner loop with zero indirect-call barrier.
- **Closed variant** matches static performance on rendering (~2.6× faster than `dynamic`) because `std::visit` is hoisted outside the loop (one dispatch per frame instead of per shape), and is **4.6× faster** than `dynamic` on runtime switching since no heap allocation occurs.
- **Functional (`std::move_only_function`)** matches `dynamic` on long render loops (both pay one indirect call per shape), but is **~2× faster** on runtime switching thanks to Small Buffer Optimization (SBO) avoiding `new`/`delete`.

[^1]: Design Patterns: Elements of Reusable Object-Oriented Software, Erich Gamma, Richard Helm, Ralph Johnson, John Vlissides, 1994, Published by Addison-Wesley Professional