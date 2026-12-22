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
#include <memory>
#include <type_traits>
#include <vector>
#include <utility>

/* 
 * Pattern: Strategy
 * Category: Behavioral
 * Approach: Type erasure
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::type_erasure {
    template <typename T>
    concept RenderPolicy = requires(const T obj, Shape s) {
        { obj.render(s) } noexcept -> std::convertible_to<std::uint64_t>;
    };

    /* Base class */
    class RenderStrategy {
    public:
        template <RenderPolicy RStrategy>
            requires (!std::same_as<std::remove_cvref_t<RStrategy>, RenderStrategy>)
        RenderStrategy(RStrategy strategy)
        : pimpl_(std::make_unique<Model<RStrategy>>(std::move(strategy)))
        {}

        ~RenderStrategy() = default;

        RenderStrategy(const RenderStrategy& other) 
        : pimpl_(other.pimpl_ ? other.pimpl_->clone() : nullptr)
        {}
        RenderStrategy& operator=(const RenderStrategy& other) {
            if (this != &other) {
                RenderStrategy copy(other);
                pimpl_ = std::move(copy.pimpl_);
            }
            return *this;
        }

        RenderStrategy(RenderStrategy&&)            noexcept = default;
        RenderStrategy& operator=(RenderStrategy&&) noexcept = default;

        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept {
            return pimpl_->render(shape);
        }
    private:
        class Concept {
        public:
            virtual ~Concept()                 = default;
            
            [[nodiscard]] virtual std::unique_ptr<Concept> clone() const = 0;
            [[nodiscard]] virtual std::uint64_t render(Shape shape) const noexcept = 0;    
        protected:
            Concept()                              = default;
            Concept(const Concept&)                = default;
            Concept& operator=(const Concept&)     = default;
            Concept(Concept&&)            noexcept = default;
            Concept& operator=(Concept&&) noexcept = default;        
        };
        
        template <typename RStrategy>
        struct Model final : Concept {
            explicit Model(RStrategy strategy) : strategy_(std::move(strategy)) {}
            [[nodiscard]] std::unique_ptr<Concept> clone() const override {
                return std::make_unique<Model<RStrategy>>(*this);
            }
            [[nodiscard]] std::uint64_t render(Shape shape) const noexcept override {
                return strategy_.render(shape);
            }
            RStrategy strategy_;
        };

        std::unique_ptr<Concept> pimpl_;
    };

    /* Concrete class 1 */
    class OpenGLStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept {
            return misc::work(shape.data, kOpenGLTag);
        }
    };

    /* Concrete class 2 */
    class DirectXStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept {
            return misc::work(shape.data, kDirectXTag);
        }
    };

    /* Concrete class 3 */
    class VulkanStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept {
            return misc::work(shape.data, kVulkanTag);
        }
    };

    /* Context class */
    class GraphicsRenderer {
    public:
        explicit GraphicsRenderer(std::vector<Shape> shapes, RenderStrategy render_strategy)
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)} 
        {}
        
        [[nodiscard]] std::uint64_t do_render() const noexcept { 
            std::uint64_t result {};
            for (const auto& sh : shapes_) { 
                result += render_strategy_.render(sh);
            } 
            return result;
        }
        
        void change_strategy(RenderStrategy render_strategy) noexcept {
            render_strategy_ = std::move(render_strategy);
        }
    private:
        std::vector<Shape> shapes_;
        RenderStrategy render_strategy_;
    };

} // namespace mpatterns::strategy::type_erasure