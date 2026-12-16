/*
 * Modern C++ Design Patterns
 * December 2026
 * 
 * Author: Stepanov V.
 * 
 * Link to repository: 
 * https://github.com/contentseeker10/modern-cpp-design-patterns
*/

#pragma once

#include "strategy_common.hpp"

#include "misc/workload.hpp"

#include <cassert>
#include <cstdint>
#include <functional>
#include <vector>
#include <utility>

/* 
 * Pattern: Strategy
 * Category: Behavioral
 * Approach: Functional
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::functional
{
    /* Concrete class 1 */
    class OpenGLStrategy {
    public:
        std::uint64_t operator()(Shape shape) const noexcept {
            return misc::work(shape.data, kOpenGLTag);
        }
    };

    /* Concrete class 2 */
    class DirectXStrategy {
    public:
        std::uint64_t operator()(Shape shape) const noexcept {
            return misc::work(shape.data, kDirectXTag);
        }
    };

    /* Concrete class 3 */
    class VulkanStrategy {
    public:
        std::uint64_t operator()(Shape shape) const noexcept {
            return misc::work(shape.data, kVulkanTag);
        }
    };

    /* Context class */
    class GraphicsRenderer {
    public:
        using RenderStrategy = std::move_only_function<std::uint64_t(Shape) const noexcept>;

        explicit GraphicsRenderer(std::vector<Shape> shapes, RenderStrategy render_strategy)
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)} 
        { assert(render_strategy_ != nullptr && "Given strategy is nullptr"); }
        
        [[nodiscard]] std::uint64_t do_render() const noexcept { 
            std::uint64_t result {};
            for (const auto& sh : shapes_) { 
                result += render_strategy_(sh);
            } 
            return result;
        }
        
        void change_strategy(RenderStrategy render_strategy) noexcept {
            assert(render_strategy != nullptr && "Given strategy is nullptr");
            render_strategy_ = std::move(render_strategy);
        }
    private:
        std::vector<Shape> shapes_;
        RenderStrategy render_strategy_;
    };
} // namespace mpatterns::strategy::functional
