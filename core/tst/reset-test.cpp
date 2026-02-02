
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "clock.h"
#include "reset.h"
#include "vector.h"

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

TEST(reset_tests, wire_extensions_extend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto res0 = sim::reset(clk, 0);  // immediately high
   auto res1 = sim::reset(clk, 10); // stays low
   sys.step(2);

   // act
   auto v0 = res0.extend(4);
   auto v1 = res1.extend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0001);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0000);
}

TEST(reset_tests, wire_extensions_signextend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto res0 = sim::reset(clk, 0);  // immediately high
   auto res1 = sim::reset(clk, 10); // stays low
   sys.step(2);

   // act
   auto v0 = res0.signextend(4);
   auto v1 = res1.signextend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b1111);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0000);
}

TEST(reset_tests, wire_extensions_append)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto res0 = sim::reset(clk, 0);  // immediately high
   auto res1 = sim::reset(clk, 10); // stays low
   sys.step(2);

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = res0.append(va);
   auto v1 = res1.append(va);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b11011);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b11010);
}

TEST(reset_tests, wire_extensions_prepend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto res0 = sim::reset(clk, 0);  // immediately high
   auto res1 = sim::reset(clk, 10); // stays low
   sys.step(2);

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = res0.prepend(vp);
   auto v1 = res1.prepend(vp);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b11101);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b01101);
}
