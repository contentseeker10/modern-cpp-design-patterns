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
        std::uint64_t operator()(Shape shape, const OpenGLStrategy& /*render_strategy*/) const noexcept { 
            return misc::work(shape.data, kOpenGLTag); 
        }
        std::uint64_t operator()(Shape shape, const DirectXStrategy& /*render_strategy*/) const noexcept {
            return misc::work(shape.data, kDirectXTag); 
        }
        std::uint64_t operator()(Shape shape, const VulkanStrategy& /*render_strategy*/) const noexcept {
            return misc::work(shape.data, kVulkanTag); 
        }
    };

    /* Closed sum of types */
    using RenderStrategy = std::variant<OpenGLStrategy, DirectXStrategy, VulkanStrategy>;

    /* Context class */
    class GraphicsRenderer {
    public:

        explicit GraphicsRenderer(std::vector<Shape> shapes, RenderStrategy render_strategy)
        : shapes_{std::move(shapes)}, render_strategy_{render_strategy}
        {}

        // NOTE: If the visitor is not implemented for the current variant type - **compilation error**.
        // NOTE: But if during variant's inner type changing it throws - we get `std::bad_variant_access`.
        // NOTE: So **Closed variant** is the only approach where `do_render()` isn't marked `noexcept`.
        template <typename Visitor = RenderVisitor>
        [[nodiscard]] std::uint64_t do_render(const Visitor& v = {}) const {
            return std::visit([this, &v](const auto& st) noexcept {
                std::uint64_t result {};
                for (const auto& sh : shapes_) {
                    result += v(sh, st);
                }
                return result;
            }, render_strategy_);
        }

        void change_strategy(RenderStrategy render_strategy) noexcept {
            render_strategy_ = render_strategy;
        }
    private:
        std::vector<Shape> shapes_;
        RenderStrategy render_strategy_;
    };
} // namespace mpatterns::strategy::closed_variant
