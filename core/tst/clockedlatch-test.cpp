
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "input.h"
#include "clock.h"
#include "clockedlatch.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "vectorconnector.h"

using namespace sim;

TEST(clockedlatch_tests, construct)
{
   // arrange
   sim::system sys;
   sim::input clk(sys, wirestate::low());
   sim::vector vec({ sys.low(), sys.low(), sys.high() });

   // act
   sim::clockedlatch lat1(sys, 2);
   sim::clockedlatch lat2(sys, "a1", 3);
   sim::clockedlatch lat3(4, clk);
   sim::clockedlatch lat4("a2", 5, clk);
   sim::clockedlatch lat5(vec);
   sim::clockedlatch lat6("a3", vec);
   sim::clockedlatch lat7(vec, clk);
   sim::clockedlatch lat8("a4", vec, clk);
   sys.stepTillStable();

   // assert
   ASSERT_THAT(lat1.name(), testing::StartsWith("unnamed"));
   ASSERT_EQ(lat1.getnoutputs(), 2);
   ASSERT_EQ(lat1.getninputs(), 3);
   ASSERT_EQ(lat1.clk().id(), sys.undefined().id());

   ASSERT_EQ(lat2.name(), "a1");
   ASSERT_EQ(lat2.getnoutputs(), 3);
   ASSERT_EQ(lat2.getninputs(), 4);
   ASSERT_EQ(lat2.clk().id(), sys.undefined().id());
   ASSERT_EQ(lat2.in()[0].id(), sys.undefined().id());

   ASSERT_THAT(lat3.name(), testing::StartsWith("unname"));
   ASSERT_EQ(lat3.getnoutputs(), 4);
   ASSERT_EQ(lat3.getninputs(), 5);
   ASSERT_EQ(lat3.clk().id(), clk.q().id());
   ASSERT_EQ(lat3.in()[0].id(), sys.undefined().id());

   ASSERT_EQ(lat4.name(), "a2");
   ASSERT_EQ(lat4.getnoutputs(), 5);
   ASSERT_EQ(lat4.getninputs(), 6);
   ASSERT_EQ(lat4.clk().id(), clk.q().id());
   ASSERT_EQ(lat4.in()[0].id(), sys.undefined().id());

   ASSERT_THAT(lat5.name(), testing::StartsWith("unname"));
   ASSERT_EQ(lat5.getnoutputs(), 3);
   ASSERT_EQ(lat5.getninputs(), 4);
   ASSERT_EQ(lat5.clk().id(), sys.undefined().id());
   ASSERT_EQ(lat5.in()[0].id(), sys.high().id());
   ASSERT_EQ(lat5.in()[1].id(), sys.low().id());
   ASSERT_EQ(lat5.in()[2].id(), sys.low().id());

   ASSERT_EQ(lat6.name(), "a3");
   ASSERT_EQ(lat6.getnoutputs(), 3);
   ASSERT_EQ(lat6.getninputs(), 4);
   ASSERT_EQ(lat6.clk().id(), sys.undefined().id());
   ASSERT_EQ(lat6.in()[0].id(), sys.high().id());

   ASSERT_THAT(lat7.name(), testing::StartsWith("unname"));
   ASSERT_EQ(lat7.getnoutputs(), 3);
   ASSERT_EQ(lat7.getninputs(), 4);
   ASSERT_EQ(lat7.clk().id(), clk.q().id());
   ASSERT_EQ(lat7.in()[0].id(), sys.high().id());

   ASSERT_EQ(lat8.name(), "a4");
   ASSERT_EQ(lat8.getnoutputs(), 3);
   ASSERT_EQ(lat8.getninputs(), 4);
   ASSERT_EQ(lat8.clk().id(), clk.q().id());
   ASSERT_EQ(lat8.in()[0].id(), sys.high().id());
}

TEST(clockedlatch_tests, clock)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::clock clk(sys, 3);
   sim::clockedlatch lat(4, clk);

   // act
   std::vector<int64_t> states;
   for (int i = 0; i < 16; ++i)
   {
      lat.setin(vector::fromLiteral(sys, 4, i));
      sys.step(1);
      auto v = lat.q().getvalue<uint64_t>();
      states.push_back(v.has_value() ? (int64_t)(v.value()) : -1);
   }

   // assert
   ASSERT_THAT(states, testing::ElementsAreArray({ -1,-1,1,1,1,4,4,4,7,7,7,10,10,10,13,13 }));
}

TEST(clockedlatch_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::clockedlatch latch(vector::fromLiteral(sys, 4, 13), sim::clock(sys, 2));

   sys.step(5);

   // act
   ss << latch;

   // assert
   ASSERT_EQ(ss.str(), "1101(13)");
}

TEST(clockedlatch_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 2);
   sim::vectorconnector bits(sys, 3);
   sim::clockedlatch latch(bits, clk);

   // act
   auto ir = latch.generateC()(latch._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, clk.q().id());
   EXPECT_EQ(code,
      "set(9,get(6));\n"
      "set(8,get(5));\n"
      "set(7,get(4));\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(clockedlatch_tests, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 2);
   sim::clockedlatch latch(vector::fromLiteral(sys, 4, 0b1010), clk);
   sys.stepRisingEdges(clk, 2);

   // act
   auto v = latch.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001010);
}

TEST(clockedlatch_tests, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 2);
   sim::clockedlatch latch(vector::fromLiteral(sys, 4, 0b1010), clk);
   sys.stepRisingEdges(clk, 2);

   // act
   auto v = latch.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111010);
}

TEST(clockedlatch_tests, vector_extensions_append)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 2);
   sim::clockedlatch latch(vector::fromLiteral(sys, 4, 0b0011), clk);
   sys.stepRisingEdges(clk, 2);

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = latch.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(clockedlatch_tests, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 2);
   sim::clockedlatch latch(vector::fromLiteral(sys, 4, 0b0011), clk);
   sys.stepRisingEdges(clk, 2);

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = latch.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(clockedlatch_tests, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 2);
   sim::clockedlatch latch(vector::fromLiteral(sys, 8, 0b10110011), clk);
   sys.stepRisingEdges(clk, 2);

   // act
   auto v1 = latch.sub(0, 4);
   auto v2 = latch.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}
