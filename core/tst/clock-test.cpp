
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "clock.h"
#include "system.h"
#include "testhelper.h"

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
