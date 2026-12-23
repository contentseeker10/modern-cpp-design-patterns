/*
 * Modern C++ Design Patterns
 * December 2026
 * 
 * Author: Stepanov V.
 * 
 * Link to repository: 
 * https://github.com/contentseeker10/modern-cpp-design-patterns
*/

#include "strategy_common.hpp"

#include "strategy_dynamic.hpp"
#include "strategy_static.hpp"
#include "strategy_closed_variant.hpp"
#include "strategy_open_variant.hpp"
#include "strategy_type_erasure.hpp"
#include "strategy_functional.hpp"

#include <benchmark/state.h>
#include <benchmark/utils.h>
#include <benchmark/registration.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#ifdef _MSC_VER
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

        MPATTERNS_NOINLINE open_variant::RenderStrategy make_open_variant_strategy(std::size_t idx) {
            switch (idx % 3) {
                case 0:  return open_variant::OpenGLStrategy{};
                case 1:  return open_variant::DirectXStrategy{};
                default: return open_variant::VulkanStrategy{};
            }
        }

        MPATTERNS_NOINLINE type_erasure::RenderStrategy make_type_erasure_strategy(std::size_t idx) {
            switch (idx % 3) {
                case 0:  return type_erasure::OpenGLStrategy{};
                case 1:  return type_erasure::DirectXStrategy{};
                default: return type_erasure::VulkanStrategy{};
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

        void bm_render_dynamic(benchmark::State& state) {
            dynamic::GraphicsRenderer gr(make_shapes(kRenderShapeCount), make_dynamic_strategy(0));
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void bm_render_static_policy(benchmark::State& state) {
            policy::GraphicsRenderer gr(make_shapes(kRenderShapeCount), policy::OpenGLStrategy());
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void bm_render_static_crtp(benchmark::State& state) {
            crtp::GraphicsRenderer gr(make_shapes(kRenderShapeCount), crtp::OpenGLStrategy());
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void bm_render_static_deducing_this(benchmark::State& state) {
            deducing_this::GraphicsRenderer gr(make_shapes(kRenderShapeCount), deducing_this::OpenGLStrategy());
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void bm_render_closed_variant(benchmark::State& state) {
            closed_variant::GraphicsRenderer gr(make_shapes(kRenderShapeCount), make_variant_strategy(0));
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void bm_render_open_variant(benchmark::State& state) {
            open_variant::GraphicsRenderer gr(make_shapes(kRenderShapeCount), make_open_variant_strategy(0));
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void bm_render_type_erasure(benchmark::State& state) {
            type_erasure::GraphicsRenderer gr(make_shapes(kRenderShapeCount), make_type_erasure_strategy(0));
            for (auto _ : state) {
                auto* ptr = &gr;
                benchmark::DoNotOptimize(ptr);
                auto res = ptr->do_render();
                benchmark::DoNotOptimize(res);
            }
            state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(kRenderShapeCount));
        }

        void bm_render_functional(benchmark::State& state) {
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

        void bm_switch_dynamic(benchmark::State& state) {
            dynamic::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_dynamic_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_dynamic_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        void bm_switch_closed_variant(benchmark::State& state) {
            closed_variant::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_variant_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_variant_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        void bm_switch_open_variant(benchmark::State& state) {
            open_variant::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_open_variant_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_open_variant_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        void bm_switch_type_erasure(benchmark::State& state) {
            type_erasure::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_type_erasure_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_type_erasure_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        void bm_switch_functional(benchmark::State& state) {
            functional::GraphicsRenderer gr(make_shapes(kSwitchShapeCount), make_functional_strategy(0));
            std::size_t step = 1;
            for (auto _ : state) {
                gr.change_strategy(make_functional_strategy(step++));
                auto res = gr.do_render();
                benchmark::DoNotOptimize(res);
            }
        }

        // NOLINTBEGIN(bugprone-throwing-static-initialization)
        BENCHMARK(bm_render_dynamic);
        BENCHMARK(bm_render_static_policy);
        BENCHMARK(bm_render_static_crtp);
        BENCHMARK(bm_render_static_deducing_this);
        BENCHMARK(bm_render_closed_variant);
        BENCHMARK(bm_render_open_variant);
        BENCHMARK(bm_render_type_erasure);
        BENCHMARK(bm_render_functional);

        BENCHMARK(bm_switch_dynamic);
        BENCHMARK(bm_switch_closed_variant);
        BENCHMARK(bm_switch_open_variant);
        BENCHMARK(bm_switch_type_erasure);
        BENCHMARK(bm_switch_functional);
        // NOLINTEND(bugprone-throwing-static-initialization)
    } // namespace
} // namespace mpatterns::strategy
