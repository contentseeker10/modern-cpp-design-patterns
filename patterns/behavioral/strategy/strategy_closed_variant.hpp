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

#include <cstdint>
#include <variant>
#include <vector>
#include <utility>

/* 
 * Pattern: Strategy
 * Category: Behavioral
 * Approach: Closed variant
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::closed_variant
{
    /* Concrete class 1 */
    class OpenGLStrategy {
    public:
        /* Maybe some state */
    };

    /* Concrete class 2 */
    class DirectXStrategy {
    public:
        /* Maybe some state */
    };

    /* Concrete class 3 */
    class VulkanStrategy {
    public:
        /* Maybe some state */
    };

    /* Operation of render for concrete classes */
    struct RenderVisitor {
        std::uint64_t operator()(Shape shape, const OpenGLStrategy&) const noexcept { 
            return misc::work(shape.data, kOpenGLTag); 
        }
        std::uint64_t operator()(Shape shape, const DirectXStrategy&) const noexcept {
            return misc::work(shape.data, kDirectXTag); 
        }
        std::uint64_t operator()(Shape shape, const VulkanStrategy&) const noexcept {
            return misc::work(shape.data, kVulkanTag); 
        }
    };

    /* Closed sum of types */
    using RenderStrategy = std::variant<OpenGLStrategy, DirectXStrategy, VulkanStrategy>;

    /* Context class */
    class GraphicsRenderer {
    public:

        explicit GraphicsRenderer(std::vector<Shape> shapes, RenderStrategy render_strategy)
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)}
        {}

        [[nodiscard]] std::uint64_t do_render() const noexcept {
            return std::visit([this](const auto& st) noexcept {
                RenderVisitor rv;
                std::uint64_t result {};
                for (const auto& sh : shapes_) {
                    result += rv(sh, st);
                }
                return result;
            }, render_strategy_);
        }

        void change_strategy(RenderStrategy render_strategy) noexcept {
            render_strategy_ = std::move(render_strategy);
        }
    private:
        std::vector<Shape> shapes_;
        RenderStrategy render_strategy_;
    };
} // namespace mpatterns::strategy::closed_variant
