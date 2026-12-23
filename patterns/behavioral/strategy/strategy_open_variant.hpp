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

#include <concepts>
#include <cstdint>
#include <variant>
#include <vector>
#include <utility>

/* 
 * Pattern: Strategy
 * Category: Behavioral
 * Approach: Open variant
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::open_variant {

    /* Concrete class 1 */
    class OpenGLStrategy {
    public:
        
    };

    /* Concrete class 2 */
    class DirectXStrategy {
    public:
        
    };

    /* Concrete class 3 */
    class VulkanStrategy {
    public:
        
    };

    /* Operation of render for concrete classes */
    struct RenderVisitor {
        [[nodiscard]] std::uint64_t operator()(Shape shape, const OpenGLStrategy& /*render_strategy*/) const noexcept {
            return misc::work(shape.data, kOpenGLTag);    
        }
        [[nodiscard]] std::uint64_t operator()(Shape shape, const DirectXStrategy& /*render_strategy*/) const noexcept {
            return misc::work(shape.data, kDirectXTag);    
        }
        [[nodiscard]] std::uint64_t operator()(Shape shape, const VulkanStrategy& /*render_strategy*/) const noexcept {
            return misc::work(shape.data, kVulkanTag);    
        }
    };

    using RenderStrategy = std::variant<OpenGLStrategy, DirectXStrategy, VulkanStrategy>;

    /* Context class */
    template <typename StrategyVariant = RenderStrategy>
    class GraphicsRenderer {
    public:

        explicit GraphicsRenderer(std::vector<Shape> shapes, StrategyVariant render_strategy = {})
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)}
        {}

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

        void change_strategy(StrategyVariant render_strategy) noexcept {
            render_strategy_ = std::move(render_strategy);
        }
    private:
        std::vector<Shape> shapes_;
        StrategyVariant render_strategy_;
    };

    template<typename Strategy>
        requires std::convertible_to<Strategy, RenderStrategy>
    GraphicsRenderer(std::vector<Shape>, Strategy) -> GraphicsRenderer<RenderStrategy>;

    GraphicsRenderer(std::vector<Shape>) -> GraphicsRenderer<RenderStrategy>;

} // namespace mpatterns::strategy::open_variant