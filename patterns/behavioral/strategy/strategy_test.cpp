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

#include <gtest/gtest.h>

#include <cstdint>
#include <vector>
#include <span>
#include <memory>

namespace mpatterns::strategy
{
    namespace
    {
        /* Standard, expected in this case scenario */
        /* Guarantees that all approaches have same algorithm and result */
        std::uint64_t expected(std::span<Shape> shapes, std::uint64_t tag) {
            std::uint64_t acc {};
            for (const auto& s : shapes) {
                acc += misc::work(s.data, tag);
            }
            return acc;
        }
    } // namespace

    
    namespace dynamic
    {
        /* Configuration for Strategy Dynamic test suite */
        class StrategyDynamicTest : public testing::Test {
        protected:
            StrategyDynamicTest() : shapes_{ 1, 2, 3, 4, 5 } {}
            std::vector<Shape> shapes_;
        };

        TEST_F(StrategyDynamicTest, OpenGLMatchesExpected) {
            GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyDynamicTest, DirectXMatchesExpected) {
            GraphicsRenderer gr(shapes_, std::make_unique<DirectXStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyDynamicTest, VulkanMatchesExpected) {
            GraphicsRenderer gr(shapes_, std::make_unique<VulkanStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyDynamicTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(std::make_unique<DirectXStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyDynamicTest, ResultDoesNotChange) {
            GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace dynamic
    
} // namespace mpatterns::strategy

