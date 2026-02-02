
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "input.h"
#include "mux.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "vectorconnector.h"

using namespace sim;

TEST(mux_tests, construct_count)
{
   // arrange
   sim::system sys;

   // act
   sim::mux mux1(sys, 8, 2);
   sim::mux mux2(sys, "aap", 2, 8);

   // assert
   ASSERT_EQ(mux1.name(), "unnamed0000");
   ASSERT_EQ(mux1.getninputs(), 34u);
   ASSERT_EQ(mux1.getnoutputs(), 8u);
   ASSERT_EQ(mux2.name(), "aap");
   ASSERT_EQ(mux2.getninputs(), 520u);
   ASSERT_EQ(mux2.getnoutputs(), 2);
}

static void mux_select(sim::mux mux, std::vector<int> values, sim::vector selector, std::string expected)
{
   // arrange
   auto sys = mux.system();
   for (auto i = 0u; i < values.size(); ++i)
   {
      auto value = values[i];
      auto mask = 1u;
      sim::vector v(sys, 0);
      for (auto j = mux.q().size(); j-- > 0; )
      {
         v = v.append((value & mask) ? sys.high() : sys.low());
         mask <<= 1;
      }
      mux.setin(i, v);
   }
   mux.setselector(selector);

   // act
   sys.stepTillStable();

   // assert
   std::vector<wirestate> states;
   for (auto i = 0u; i < mux.q().size(); i++)
   {
      states.push_back(mux.q()[i].state());
   }
   EXPECT_THAT(wirestateToString(states), testing::Eq(expected));
}

TEST(mux_tests, select)
{
   sim::system sys;

   mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys.low(), sys.low()), "lllh");
   mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys.low(), sys.high()), "llhl");
   mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys.high(), sys.low()), "llhh");
   mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys.high(), sys.high()), "lhll");

   mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys.low(), sys.low()), "llllllll");
   mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys.low(), sys.high()), "hhhhhhhh");
   mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys.high(), sys.low()), "hhhhhlhl");
   mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys.high(), sys.high()), "llllhlhl");
}

TEST(mux_tests, select_selector_undefined)
{
   sim::system sys;

   mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys.undefined(), sys.low()), "....");
   mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys.low(), sys.undefined()), "....");
}

TEST(mux_tests, select_input_undefined)
{
   // arrange
   sim::system sys;
   sim::mux mux(sys, 4, 1);

   mux.setin(0, stringToVector(sys, "lxhl"));
   mux.setin(1, stringToVector(sys, "hllh"));

   // act
   mux.setselector(sim::stringToVector(sys, "l"));
   sys.step(2);
   auto v0 = vectorToString(mux.q());

   mux.setselector(sim::stringToVector(sys, "h"));
   sys.step(2);
   auto v1 = vectorToString(mux.q());

   // assert
   EXPECT_THAT(v0, "LxHL");
   EXPECT_THAT(v1, "HLLH");
}

TEST(mux_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::input i(sys, wirestate::low());
   sim::mux m(sys, 3, 1);
   m.setin(0, sim::vector(sys.low(), sys.low(), sys.low()));
   m.setin(1, sim::vector(sys.high(), sys.high(), sys.high()));
   m.setselector(sim::vector(i));

   // act
   ss << m;
   sys.step(1);
   ss << m;

   i = wirestate::high();
   sys.step(1);
   ss << m;

   sys.step(1);
   ss << m;

   // assert
   ASSERT_EQ(ss.str(), "...(?)...(?)000(0)111(7)");
}

TEST(mux_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::vectorconnector selector(sys, 2);
   sim::vectorconnector bits(sys, 12);
   sim::mux mux(selector, 3);
   mux.setin(0, bits.sub(0, 3));
   mux.setin(1, bits.sub(3, 3));
   mux.setin(2, bits.sub(6, 3));
   mux.setin(3, bits.sub(9, 3));

   // act
   auto ir = mux.generateC()(mux._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "uint32_t selector2 = 0b00;\n"
      "if (get(4)) selector2 |= 0b10;\n"
      "if (get(3)) selector2 |= 0b01;\n"
      "switch (selector2)\n"
      "{\n"
      "case 0:\n"
      "   set(17,get(5));\n"
      "   set(18,get(6));\n"
      "   set(19,get(7));\n"
      "   break;\n"
      "case 1:\n"
      "   set(17,get(8));\n"
      "   set(18,get(9));\n"
      "   set(19,get(10));\n"
      "   break;\n"
      "case 2:\n"
      "   set(17,get(11));\n"
      "   set(18,get(12));\n"
      "   set(19,get(13));\n"
      "   break;\n"
      "case 3:\n"
      "   set(17,get(14));\n"
      "   set(18,get(15));\n"
      "   set(19,get(16));\n"
      "   break;\n"
      "}\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(mux_tests, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   sim::mux mux(sys, 4, 1);
   mux.setin(0, sim::vector::fromLiteral(sys, 4, 0b1010));
   mux.setin(1, sim::vector::fromLiteral(sys, 4, 0b0101));
   mux.setselector(sim::vector::fromLiteral(sys, 1, 0));
   sys.stepTillStable();

   // act
   auto v = mux.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001010);
}

TEST(mux_tests, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   sim::mux mux(sys, 4, 1);
   mux.setin(0, sim::vector::fromLiteral(sys, 4, 0b1010));
   mux.setin(1, sim::vector::fromLiteral(sys, 4, 0b0101));
   mux.setselector(sim::vector::fromLiteral(sys, 1, 0));
   sys.stepTillStable();

   // act
   auto v = mux.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111010);
}

TEST(mux_tests, vector_extensions_append)
{
   // arrange
   sim::system sys;
   sim::mux mux(sys, 4, 1);
   mux.setin(0, sim::vector::fromLiteral(sys, 4, 0b0011));
   mux.setin(1, sim::vector::fromLiteral(sys, 4, 0b0000));
   mux.setselector(sim::vector::fromLiteral(sys, 1, 0));
   sys.stepTillStable();

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = mux.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(mux_tests, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   sim::mux mux(sys, 4, 1);
   mux.setin(0, sim::vector::fromLiteral(sys, 4, 0b0011));
   mux.setin(1, sim::vector::fromLiteral(sys, 4, 0b0000));
   mux.setselector(sim::vector::fromLiteral(sys, 1, 0));
   sys.stepTillStable();

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = mux.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(mux_tests, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   sim::mux mux(sys, 8, 1);
   mux.setin(0, sim::vector::fromLiteral(sys, 8, 0b10110011));
   mux.setin(1, sim::vector::fromLiteral(sys, 8, 0));
   mux.setselector(sim::vector::fromLiteral(sys, 1, 0));
   sys.stepTillStable();

   // act
   auto v1 = mux.sub(0, 4);
   auto v2 = mux.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}
