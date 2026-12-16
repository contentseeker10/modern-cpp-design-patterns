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

Measured with **Google Benchmark v1.10.0** in **Release** mode 
- MSVC 14.51 
- Intel Core i5 14700KF [20 × 3494 MHz CPU]

### Render (10,000 shapes per call)

| Approach | CPU Time | vs. Dynamic |
| :--- | ---: | ---: |
| **Dynamic** | 12,730 ns | 1.00× |
| **Policy** | 5,559 ns | 2.29× faster |
| **CRTP** | 5,625 ns | 2.26× faster |
| **Deducing `this`** | 5,999 ns | 2.12× faster |
| **Closed variant** | 4,883 ns | 2.61× faster |
| **Functional** | 13,253 ns | 0.96× |

### Runtime strategy switch + render (64 shapes per call)

| Approach | CPU Time | vs. Dynamic |
| :--- | ---: | ---: |
| **Dynamic** | 173 ns | 1.00× |
| **Functional** | 87.9 ns | 1.97× faster |
| **Closed variant** | 37.6 ns | 4.60× faster |

[^1]: Design Patterns: Elements of Reusable Object-Oriented Software, Erich Gamma, Richard Helm, Ralph Johnson, John Vlissides, 1994, Published by Addison-Wesley Professional