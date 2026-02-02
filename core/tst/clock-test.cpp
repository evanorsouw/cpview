
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "clock.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"

using namespace sim;

static void verifyProcess(uint32_t interval, std::string expected)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, interval);

   // act
   std::vector<wirestate> states;
   for (auto i = 0u; i < interval * 4; ++i)
   {
      sys.step(1);
      states.push_back(clk.q().state());
   }

   // assert
   EXPECT_THAT(wirestateToString(states), testing::Eq(expected));
}

TEST(clock_tests, process)
{
   verifyProcess(2, "HLHLHLHl");
   verifyProcess(3, "hHLhHLhHLhHl");
   verifyProcess(4, "hHlLhHlLhHlLhHll");
   verifyProcess(5, "hhHlLhhHlLhhHlLhhHll");
}

TEST(clock_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::clock clk(sys, 4);

   // act
   sys.step(1);
   ss << clk;
   sys.step(1);
   ss << clk;
   sys.step(1);
   ss << clk;
   sys.step(1);
   ss << clk;
   sys.step(1);
   ss << clk;

   // assert
   ASSERT_EQ(ss.str(), "00110");
}

TEST(clock_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);

   // act
   auto ir = clk.generateC()(clk._elementstate.get());

   // assert
   EXPECT_EQ(ir.code, nullptr);
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(clock_tests, wire_extensions_extend)
{
   // arrange
   sim::system sys;
   auto clk0 = sim::clock(sys, 3);
   auto clk1 = sim::clock(sys, 8);
   sys.step(2);  // clk0.q = 1, clk1.q = 0

   // act
   auto v0 = clk0.extend(4);
   auto v1 = clk1.extend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0001);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0000);
}

TEST(clock_tests, wire_extensions_signextend)
{
   // arrange
   sim::system sys;
   auto clk0 = sim::clock(sys, 3);
   auto clk1 = sim::clock(sys, 8);
   sys.step(2);  // clk0.q = 1, clk1.q = 0

   // act
   auto v0 = clk0.signextend(4);
   auto v1 = clk1.signextend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b1111);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0000);
}

TEST(clock_tests, wire_extensions_append)
{
   // arrange
   sim::system sys;
   auto clk0 = sim::clock(sys, 3);
   auto clk1 = sim::clock(sys, 8);
   sys.step(2);  // clk0.q = 1, clk1.q = 0

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = clk0.append(va);
   auto v1 = clk1.append(va);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b11011);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b11010);
}

TEST(clock_tests, wire_extensions_prepend)
{
   // arrange
   sim::system sys;
   auto clk0 = sim::clock(sys, 3);
   auto clk1 = sim::clock(sys, 8);
   sys.step(2);  // clk0.q = 1, clk1.q = 0

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = clk0.prepend(vp);
   auto v1 = clk1.prepend(vp);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b11101);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b01101);
}
