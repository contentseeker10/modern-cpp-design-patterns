# Strategy

Behavioral Design Pattern

#### Intent

Define a family of algorithms, encapsulate each one, and make them interchangeable. Strategy lets the algorithm vary independently from clients that use it.[^1]

#### Scenario

Game engine with need of multiple graphics frameworks (OpenGL, DirectX, Vulkan) for drawing geometry.

## Possible approaches

1. **[Dynamic](strategy_dynamic.hpp)**
2. **[Static](strategy_static.hpp)**
   - policy with concept
   - CRTP
   - deducing this
3. **[Closed variant](strategy_closed_variant.hpp)**
4. **[Type erasure](strategy_type_erasure.hpp)**
5. **[Open variant](strategy_open_variant.hpp)** *(experimental)*
6. **[Functional](strategy_functional.hpp)**

## Benchmarks

Measured with **Google Benchmark** in **Release** mode:
- MSVC 19.52
- Clang 22.1.3 (LLVM)
- Intel Core i5-14600KF [20 × 3494 MHz CPU]

### Render (10,000 shapes per call)

| Approach | MSVC 19.52 | vs. Dynamic | Clang 22.1.3 | vs. Dynamic |
| :--- | ---: | ---: | ---: | ---: |
| **Dynamic** | 7,499 ns | 1.00× | 7,499 ns | 1.00× |
| **Policy** | 2,609 ns | 2.87× | 2,999 ns | 2.50× |
| **CRTP** | 2,431 ns | 3.08× | 2,999 ns | 2.50× |
| **Deducing `this`** | 2,550 ns | 2.94× | 2,999 ns | 2.50× |
| **Closed variant** | 2,455 ns | 3.05× | 3,048 ns | 2.46× |
| **Open variant** | 2,448 ns | 3.06× | 3,013 ns | 2.49× |
| **Type erasure** | 7,847 ns | 0.96× | 9,835 ns | 0.76× |
| **Functional** | 7,673 ns | 0.98× | 9,033 ns | 0.83× |

### Runtime strategy switch + render (64 shapes per call)

| Approach | MSVC 19.52 | vs. Dynamic | Clang 22.1.3 | vs. Dynamic |
| :--- | ---: | ---: | ---: | ---: |
| **Dynamic** | 65.6 ns | 1.00× | 73.2 ns | 1.00× |
| **Closed variant** | 19.9 ns | 3.30× | 19.5 ns | 3.75× |
| **Open variant** | 20.5 ns | 3.20× | 19.5 ns | 3.75× |
| **Type erasure** | 71.1 ns | 0.92× | 85.4 ns | 0.86× |
| **Functional** | 71.5 ns | 0.92× | 69.8 ns | 1.05× |

[^1]: Design Patterns: Elements of Reusable Object-Oriented Software, Erich Gamma, Richard Helm, Ralph Johnson, John Vlissides, 1994, Published by Addison-Wesley Professional