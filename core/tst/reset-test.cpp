
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "clock.h"
#include "reset.h"

using namespace sim;

TEST(reset_tests, construct)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);

   //act
   sim::reset r1(clk, 10);
   sim::reset r2("res", clk, 20);
   sys.step(2);

   // assert
   EXPECT_EQ(r1.q().state(), wirestate::low());
   EXPECT_THAT(r1.name(), testing::StartsWith("unnamed"));

   EXPECT_EQ(r2.q().state(), wirestate::low());
   EXPECT_EQ(r2.name(), "res");
}

TEST(reset_tests, changeOutputAfterLatency)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);
   sim::reset res(clk, 10);
   sys.step(2);

   //act
   auto s1 = res.q().state();
   sys.stepRisingEdges(clk, 9);
   auto s2 = res.q().state();
   sys.stepRisingEdges(clk, 1);
   auto s3 = res.q().state();
   sys.stepRisingEdges(clk, 999);
   auto s4 = res.q().state();

   // assert
   EXPECT_EQ(s1, wirestate::low());
   EXPECT_EQ(s2, wirestate::low());
   EXPECT_EQ(s3, wirestate::high().transitionSet());
   EXPECT_EQ(s4, wirestate::high());
}

TEST(reset_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 2);
   sim::reset res(clk, 5);

   // act
   auto ir = res.generateC()(res._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, clk.q().id());
   EXPECT_EQ(code,
      "static int countdown1 = 5;\n"
      "if (countdown1 > 0)\n"
      "   countdown1--;\n"
      "set(4, countdown1 == 0);\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}
