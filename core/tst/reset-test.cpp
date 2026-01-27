
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "reset.h"

using namespace sim;

TEST(reset_tests, construct)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);

   //act
   sim::reset r1(sys, clk, 10);
   sim::reset r2(sys, "res", clk, 20);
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
   sim::reset res(sys, clk, 10);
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
