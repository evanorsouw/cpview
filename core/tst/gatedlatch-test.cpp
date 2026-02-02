
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "input.h"
#include "gatedlatch.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "vectorconnector.h"
#include "wireconnector.h"

using namespace sim;

TEST(gatedlatch_tests, construct)
{
   // arrange
   sim::system sys;
   sim::input enable(sys, wirestate::low());
   sim::input reset(sys, wirestate::high());
   sim::vector vec({ sys.low(), sys.low(), sys.high() });

   // act
   sim::gatedlatch lat1(sys, 2);
   sim::gatedlatch lat2(sys, "a1", 3);
   sim::gatedlatch lat3(4, enable, reset);
   sim::gatedlatch lat4("a2", 5, enable, reset);
   sim::gatedlatch lat5(vec);
   sim::gatedlatch lat6("a3", vec);
   sim::gatedlatch lat7(vec, enable, reset);
   sim::gatedlatch lat8("a4", vec, enable, reset);
   sys.stepTillStable();

   // assert
   ASSERT_THAT(lat1.name(), testing::StartsWith("unnamed"));
   ASSERT_EQ(lat1.getnoutputs(), 2);
   ASSERT_EQ(lat1.getninputs(), 4);
   ASSERT_EQ(lat1.enable().id(), sys.undefined().id());
   ASSERT_EQ(lat1.reset().id(), sys.undefined().id());

   ASSERT_EQ(lat2.name(), "a1");
   ASSERT_EQ(lat2.getnoutputs(), 3);
   ASSERT_EQ(lat2.getninputs(), 5);
   ASSERT_EQ(lat2.enable().id(), sys.undefined().id());
   ASSERT_EQ(lat2.reset().id(), sys.undefined().id());
   ASSERT_EQ(lat2.in()[0].id(), sys.undefined().id());

   ASSERT_THAT(lat3.name(), testing::StartsWith("unname"));
   ASSERT_EQ(lat3.getnoutputs(), 4);
   ASSERT_EQ(lat3.getninputs(), 6);
   ASSERT_EQ(lat3.enable().id(), enable.q().id());
   ASSERT_EQ(lat3.reset().id(), reset.q().id());
   ASSERT_EQ(lat3.in()[0].id(), sys.undefined().id());

   ASSERT_EQ(lat4.name(), "a2");
   ASSERT_EQ(lat4.getnoutputs(), 5);
   ASSERT_EQ(lat4.getninputs(), 7);
   ASSERT_EQ(lat4.enable().id(), enable.q().id());
   ASSERT_EQ(lat4.reset().id(), reset.q().id());
   ASSERT_EQ(lat4.in()[0].id(), sys.undefined().id());

   ASSERT_THAT(lat5.name(), testing::StartsWith("unname"));
   ASSERT_EQ(lat5.getnoutputs(), 3);
   ASSERT_EQ(lat5.getninputs(), 5);
   ASSERT_EQ(lat5.enable().id(), sys.undefined().id());
   ASSERT_EQ(lat5.reset().id(), sys.undefined().id());
   ASSERT_EQ(lat5.in()[0].id(), sys.high().id());
   ASSERT_EQ(lat5.in()[1].id(), sys.low().id());
   ASSERT_EQ(lat5.in()[2].id(), sys.low().id());

   ASSERT_EQ(lat6.name(), "a3");
   ASSERT_EQ(lat6.getnoutputs(), 3);
   ASSERT_EQ(lat6.getninputs(), 5);
   ASSERT_EQ(lat6.enable().id(), sys.undefined().id());
   ASSERT_EQ(lat6.reset().id(), sys.undefined().id());
   ASSERT_EQ(lat6.in()[0].id(), sys.high().id());

   ASSERT_THAT(lat7.name(), testing::StartsWith("unname"));
   ASSERT_EQ(lat7.getnoutputs(), 3);
   ASSERT_EQ(lat7.getninputs(), 5);
   ASSERT_EQ(lat7.enable().id(), enable.q().id());
   ASSERT_EQ(lat7.reset().id(), reset.q().id());
   ASSERT_EQ(lat7.in()[0].id(), sys.high().id());

   ASSERT_EQ(lat8.name(), "a4");
   ASSERT_EQ(lat8.getnoutputs(), 3);
   ASSERT_EQ(lat8.getninputs(), 5);
   ASSERT_EQ(lat8.enable().id(), enable.q().id());
   ASSERT_EQ(lat8.reset().id(), reset.q().id());
   ASSERT_EQ(lat8.in()[0].id(), sys.high().id());
}

TEST(gatedlatch_tests, enable)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::input i1(sys, wirestate::low());
   sim::input enable2(sys, wirestate::high());
   sim::gatedlatch lat1(sim::vector(i1), sys.high(), sys.low());
   sim::gatedlatch lat2(sim::vector(i1), enable2, sys.low());

   // act
   sys.stepTillStable();
   enable2 = wirestate::low();
   i1 = wirestate::high();
   sys.stepTillStable();

   // assert
   //ASSERT_EQ(lat1.q()[0].state(), wirestate::high());
   ASSERT_EQ(lat2.q()[0].state(), wirestate::low());
}

TEST(gatedlatch_tests, reset)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::input i1(sys, wirestate::low());
   sim::input reset2(sys, wirestate::low());
   sim::gatedlatch lat1(sim::vector(i1), sys.high(), sys.low());
   sim::gatedlatch lat2(sim::vector(i1), sys.high(), reset2);

   // act
   auto at1 = sys.stepTillStable();
   reset2 = wirestate::high();
   i1 = wirestate::high();
   auto at2 = sys.stepTillStable();

   // assert
   ASSERT_EQ(lat1.q()[0].state(), wirestate::high().transitionSet());
   ASSERT_EQ(lat2.q()[0].state(), wirestate::low());
}

TEST(gatedlatch_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::input enable(sys, wirestate::high());
   sim::input i1(sys, wirestate::low());
   sim::input i2(sys, wirestate::high());
   sim::vector vec({ i2, i1 });
   sim::gatedlatch latch(vec, enable, sys.low());

   sys.stepTillStable();

   // act
   ss << latch;

   i1 = wirestate::high();

   sys.step(1);
   ss << latch;
   sys.step(1);
   ss << latch;

   // assert
   ASSERT_EQ(ss.str(), "10(2)10(2)11(3)");
}

TEST(gatedlatch_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::vectorconnector bits(sys, 3);
   sim::wireconnector enable(sys);
   sim::wireconnector reset(sys);
   sim::gatedlatch latch(bits, enable, reset);

   // act
   auto ir = latch.generateC()(latch._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "if (get(7))\n"
      "{\n"
      "   set(10,0);\n"
      "   set(9,0);\n"
      "   set(8,0);\n"
      "}\n"
      "else\n"
      "{\n"
      "   if (get(6))\n"
      "   {\n"
      "      set(10,get(5));\n"
      "      set(9,get(4));\n"
      "      set(8,get(3));\n"
      "   }\n"
      "}\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(gatedlatch_tests, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   sim::gatedlatch latch(vector::fromLiteral(sys, 4, 0b1010), sys.high(), sys.low());
   sys.stepTillStable();

   // act
   auto v = latch.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001010);
}

TEST(gatedlatch_tests, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   sim::gatedlatch latch(vector::fromLiteral(sys, 4, 0b1010), sys.high(), sys.low());
   sys.stepTillStable();

   // act
   auto v = latch.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111010);
}

TEST(gatedlatch_tests, vector_extensions_append)
{
   // arrange
   sim::system sys;
   sim::gatedlatch latch(vector::fromLiteral(sys, 4, 0b0011), sys.high(), sys.low());
   sys.stepTillStable();

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = latch.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(gatedlatch_tests, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   sim::gatedlatch latch(vector::fromLiteral(sys, 4, 0b0011), sys.high(), sys.low());
   sys.stepTillStable();

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = latch.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(gatedlatch_tests, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   sim::gatedlatch latch(vector::fromLiteral(sys, 8, 0b10110011), sys.high(), sys.low());
   sys.stepTillStable();

   // act
   auto v1 = latch.sub(0, 4);
   auto v2 = latch.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}

