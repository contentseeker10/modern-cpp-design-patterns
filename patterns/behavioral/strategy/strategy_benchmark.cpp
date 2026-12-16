/*
 * Modern C++ Design Patterns
 * December 2026
 * 
 * Author: Stepanov V.
 * 
 * Link to repository: 
 * https://github.com/contentseeker10/modern-cpp-design-patterns
*/

#include "strategy_dynamic.hpp"
#include "strategy_static.hpp"
#include "strategy_closed_variant.hpp"
#include "strategy_functional.hpp"

#include <benchmark/benchmark.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#if defined(_MSC_VER)
    #define MPATTERNS_NOINLINE __declspec(noinline)
#else
    #define MPATTERNS_NOINLINE __attribute__((noinline))
#endif

namespace mpatterns::strategy
{
    namespace
    {
        inline constexpr std::size_t kRenderShapeCount = 10'000;
        inline constexpr std::size_t kSwitchShapeCount = 64;

        std::vector<Shape> make_shapes(std::size_t count) {
            std::vector<Shape> shapes;
            shapes.reserve(count);
            for (std::size_t i = 0; i < count; ++i) {
                shapes.emplace_back(static_cast<std::uint64_t>(i + 1));
            }
            return shapes;
        }

        /* Non-inlined factories prevent devirtualization / constant folding of runtime choice */
        MPATTERNS_NOINLINE std::unique_ptr<dynamic::RenderStrategy> make_dynamic_strategy(std::size_t idx) {
            switch (idx % 3) {
                case 0:  return std::make_unique<dynamic::OpenGLStrategy>();
                case 1:  return std::make_unique<dynamic::DirectXStrategy>();
                default: return std::make_unique<dynamic::VulkanStrategy>();
            }
        }

        MPATTERNS_NOINLINE closed_variant::RenderStrategy make_variant_strategy(std::size_t idx) {
            switch (idx % 3) {
                case 0:  return closed_variant::OpenGLStrategy{};
                case 1:  return closed_variant::DirectXStrategy{};
                default: return closed_variant::VulkanStrategy{};
            }
        }

        MPATTERNS_NOINLINE functional::GraphicsRenderer::RenderStrategy make_functional_strategy(std::size_t idx) {
            switch (idx % 3) {
                case 0:  return functional::OpenGLStrategy{};
                case 1:  return functional::DirectXStrategy{};
                default: return functional::VulkanStrategy{};
            }
        }

        /* --- Render benchmarks (10 000 shapes per call) --- */

        void BM_Render_Dynamic(benchmark::State& state) {
            dynamic::GraphicsRenderer gr(make_shapes(kRenderShapeCount), make_dynamic_strategy(0));
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void BM_Render_StaticPolicy(benchmark::State& state) {
            policy::GraphicsRenderer gr(make_shapes(kRenderShapeCount), policy::OpenGLStrategy{});
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void BM_Render_StaticCRTP(benchmark::State& state) {
            crtp::GraphicsRenderer gr(make_shapes(kRenderShapeCount), crtp::OpenGLStrategy{});
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void BM_Render_StaticDeducingThis(benchmark::State& state) {
            deducing_this::GraphicsRenderer gr(make_shapes(kRenderShapeCount), deducing_this::OpenGLStrategy{});
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void BM_Render_ClosedVariant(benchmark::State& state) {
            closed_variant::GraphicsRenderer gr(make_shapes(kRenderShapeCount), make_variant_strategy(0));
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void BM_Render_Functional(benchmark::State& state) {
            functional::GraphicsRenderer gr(make_shapes(kRenderShapeCount), make_functional_strategy(0));
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        /* --- Runtime strategy switch + render benchmarks (64 shapes per call) --- */

        void BM_Switch_Dynamic(benchmark::State& state) {
            dynamic::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_dynamic_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_dynamic_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        void BM_Switch_ClosedVariant(benchmark::State& state) {
            closed_variant::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_variant_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_variant_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        void BM_Switch_Functional(benchmark::State& state) {
            functional::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_functional_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_functional_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        BENCHMARK(BM_Render_Dynamic);
        BENCHMARK(BM_Render_StaticPolicy);
        BENCHMARK(BM_Render_StaticCRTP);
        BENCHMARK(BM_Render_StaticDeducingThis);
        BENCHMARK(BM_Render_ClosedVariant);
        BENCHMARK(BM_Render_Functional);

        BENCHMARK(BM_Switch_Dynamic);
        BENCHMARK(BM_Switch_ClosedVariant);
        BENCHMARK(BM_Switch_Functional);
    } // namespace
} // namespace mpatterns::strategy
