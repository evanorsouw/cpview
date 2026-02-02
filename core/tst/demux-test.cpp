
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "input.h"
#include "demux.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "vectorconnector.h"

using namespace sim;

TEST(demux_tests, construct_count)
{
   // arrange
   sim::system sys;

   // act
   sim::demux demux1(sys, 8, 2);
   sim::demux demux2(sys, "aap", 2, 8);

   // assert
   EXPECT_EQ(demux1.name(), "unnamed0000");
   EXPECT_EQ(demux1.getninputs(), 10u);
   EXPECT_EQ(demux1.getnoutputs(), 32u);
   EXPECT_EQ(demux1.size(), 8u);
   EXPECT_EQ(demux2.name(), "aap");
   EXPECT_EQ(demux2.getninputs(), 10u);
   EXPECT_EQ(demux2.getnoutputs(), 512);
   EXPECT_EQ(demux2.size(), 2);
}

static void demux_select(sim::demux demux, sim::vector input, sim::vector selector, std::string expected)
{
   // arrange
   auto sys = demux.system();
   demux.setin(input).setselector(selector);

   // act
   sys.stepTillStable();

   // assert
   std::vector<wirestate> states;
   for (auto i = 0u; i < demux.noutputs(); i++)
   {
      for (auto j = 0u; j < demux.size(); j++)
      {
         states.push_back(demux[i][j].state());
      }
   }
   EXPECT_THAT(wirestateToString(states), testing::Eq(expected));
}

TEST(demux_tests, select)
{
   sim::system sys;

   demux_select(sim::demux(sys, 4, 2), sim::vector::fromLiteral(sys, 4, 0b1111), sim::vector::fromLiteral(sys,2,0), 
      "llllllllllllhhhh");
   demux_select(sim::demux(sys, 4, 2), sim::vector::fromLiteral(sys, 4, 0b0001), sim::vector::fromLiteral(sys,2,3), 
      "lllhllllllllllll");
}

TEST(demux_tests, select_selector_undefined)
{
   sim::system sys;

   demux_select(sim::demux(sys, 4, 2), sim::vector::fromLiteral(sys, 4, 0b1111), stringToVector(sys, "xl"),
      "................");
   demux_select(sim::demux(sys, 4, 2), sim::vector::fromLiteral(sys, 4, 0b1111), stringToVector(sys, "hx"),
      "................");
}

TEST(demux_tests, select_input_undefined)
{
   // arrange
   sim::system sys;
   sim::demux demux(sys, 4, 1);

   demux.setin(stringToVector(sys, "lxhl"));

   // act
   demux.setselector(sim::stringToVector(sys, "l"));
   sys.stepTillStable();

   auto v0 = vectorToString(demux[0]);
   auto v1 = vectorToString(demux[1]);

   // assert
   EXPECT_THAT(v0, "LxHL");
   EXPECT_THAT(v1, "LLLL");
}

TEST(demux_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::vectorconnector selector(sys, 2);
   sim::vectorconnector input(sys, 3);
   sim::demux demux(selector, 3);
   demux.setin(input);

   // act
   auto ir = demux.generateC()(demux._elementstate.get());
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
      "   set(8,get(5));\n"
      "   set(9,get(6));\n"
      "   set(10,get(7));\n"
      "   set(11,0);\n"
      "   set(12,0);\n"
      "   set(13,0);\n"
      "   set(14,0);\n"
      "   set(15,0);\n"
      "   set(16,0);\n"
      "   set(17,0);\n"
      "   set(18,0);\n"
      "   set(19,0);\n"
      "   break;\n"
      "case 1:\n"
      "   set(8,0);\n"
      "   set(9,0);\n"
      "   set(10,0);\n"
      "   set(11,get(5));\n"
      "   set(12,get(6));\n"
      "   set(13,get(7));\n"
      "   set(14,0);\n"
      "   set(15,0);\n"
      "   set(16,0);\n"
      "   set(17,0);\n"
      "   set(18,0);\n"
      "   set(19,0);\n"
      "   break;\n"
      "case 2:\n"
      "   set(8,0);\n"
      "   set(9,0);\n"
      "   set(10,0);\n"
      "   set(11,0);\n"
      "   set(12,0);\n"
      "   set(13,0);\n"
      "   set(14,get(5));\n"
      "   set(15,get(6));\n"
      "   set(16,get(7));\n"
      "   set(17,0);\n"
      "   set(18,0);\n"
      "   set(19,0);\n"
      "   break;\n"
      "case 3:\n"
      "   set(8,0);\n"
      "   set(9,0);\n"
      "   set(10,0);\n"
      "   set(11,0);\n"
      "   set(12,0);\n"
      "   set(13,0);\n"
      "   set(14,0);\n"
      "   set(15,0);\n"
      "   set(16,0);\n"
      "   set(17,get(5));\n"
      "   set(18,get(6));\n"
      "   set(19,get(7));\n"
      "   break;\n"
      "}\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

