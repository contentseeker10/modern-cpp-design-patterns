> [!CAUTION]
> This catalog is still in development. The planned release is scheduled for March 2027.

# Modern C++ Design Patterns

A collection of design patterns (originally described in the GoF book "Design Patterns", 1994), implemented in Modern C++ using different approaches.

## Contents

- **[Creational](patterns/creational/)**
- **[Structural](patterns/structural/)**
- **[Behavioral](patterns/behavioral/)**
    - [Strategy](patterns/behavioral/strategy/)

## Covered approaches

Note that **not** every pattern uses all of the approaches listed below.

- **Dynamic** (classic GoF)
- **Static** (policy with concepts, CRTP, deducing `this`, mixin)
- **Closed variant** (`std::variant`)
- **Open variant** *(experimental)* (C++ implementation of [Jacques Garrigue’s polymorphic variants solution](https://www.math.nagoya-u.ac.jp/~garrigue/papers/variant-reuse.pdf) to [Wadler’s Expression Problem](https://en.wikipedia.org/wiki/Expression_problem))
- **Type erasure** (custom type erasure)
- **Functional** (lambdas, `std::function`)

## Comparison of approaches

To compare different approaches, I used the **Google Benchmark** framework. Here are example benchmark results for selected patterns implemented using different approaches:

***TABLE OF BENCHMARK RESULTS ACROSS DIFFERENT COMPILERS.***

You can find benchmarks in each pattern’s directory.

## Test suite

All patterns and their approaches are covered with unit tests using the **GoogleTest** framework.

## Build & run

Project uses CMake 4.3+ for building.
```
# cmake cli...
```

Run tests to verify correctness:
```
# still cmake cli..?
```

Run benchmark to compare approaches' performance:
```
# this one is for getting results right in console
```

You can also export results to JSON/CSV:
```
# this one with flags to export in .json/csv format
```

## Disclaimer

AI tools were used during the development of this repository, particularly for scaffolding the repository structure, improving text readability, and conducting extended research on implementation approaches.

Models used: Gemini 4 (Neon, Hydrogen) via Antigravity.

## Contribution

Pull requests are welcome! Please follow the [contribution guidelines](docs/CONTRIBUTING.md).

## License

MIT License.