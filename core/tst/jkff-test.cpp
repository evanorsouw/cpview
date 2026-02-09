#include <memory>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "clock.h"
#include "input.h"
#include "jkff.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "wireconnector.h"

using namespace sim;

static void verifyProcess(wirestate ffinitstate, wirestate jstate, wirestate kstate, const std::string& expected)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);
   sim::jkff ff(clk, sys.createwire(jstate), sys.createwire(kstate));
   sys.setwirestate(ff.q(), ffinitstate);
   sys.setwirestate(ff.nq(), ffinitstate.inverted());

   // act
   std::vector<wirestate> qStates;
   std::vector<wirestate> nqStates;
   for (int i = 0; i < 8; ++i)
   {
      sys.step(1);
      qStates.push_back(ff.q().state());
      nqStates.push_back(ff.nq().state());
   }

   // assert
   EXPECT_THAT(wirestateToString(qStates), testing::Eq(expected));
   EXPECT_THAT(wirestateToString(nqStates, true), testing::Eq(expected));
}

TEST(jkff_tests, process)
{
   verifyProcess(wirestate::low(), wirestate::low(), wirestate::low(), "llllllll");
   verifyProcess(wirestate::high(), wirestate::low(), wirestate::low(), "hhhhhhhh");
   verifyProcess(wirestate::low(), wirestate::high(), wirestate::low(), "hhhhhHll");
   verifyProcess(wirestate::high(), wirestate::high(), wirestate::low(), "hhhhhhhh");
   verifyProcess(wirestate::low(), wirestate::low(), wirestate::high(), "llllllll");
   verifyProcess(wirestate::high(), wirestate::low(), wirestate::high(), "lllllLhh");
   verifyProcess(wirestate::low(), wirestate::high(), wirestate::high(), "llLhhHll");
   verifyProcess(wirestate::high(), wirestate::high(), wirestate::high(), "hhHllLhh");
}

TEST(jkff_tests, process_jk_undefined_low_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::low);
   sim::clock clk(sys, 3);
   sim::jkff ff(clk, sys.high(), sys.low());
   sys.stepRisingEdges(clk, 2);  // Q = high

   // act
   ff.setj(sys.undefined());
   ff.setk(sys.undefined());
   sys.stepRisingEdges(clk, 1);  // JK=00 => no change

   // assert
   EXPECT_EQ(ff.q().state().logicstate(), 1);
   EXPECT_EQ(ff.nq().state().logicstate(), 0);
}

TEST(jkff_tests, process_jk_undefined_random_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::random);
   sim::clock clk(sys, 3);
   sim::jkff ff(clk, sys.undefined(), sys.undefined());
   sys.stepRisingEdges(clk, 2);

   std::map<int, int> states;
   // act
   for (int i = 0; i < 100; ++i)
   {
      sys.stepRisingEdges(clk, 1);
      states[ff.q().state().logicstate()]++;
   }

   // assert
   EXPECT_TRUE(states[0] > 1);
   EXPECT_TRUE(states[1] > 1);
}

TEST(jkff_tests, process_d_undefined_exception_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::exception);
   sim::clock clk(sys, 3);
   sim::jkff ff(clk, sys.undefined(), sys.undefined());

   // act/assert
   EXPECT_THROW(sys.stepRisingEdges(clk, 2), std::runtime_error);
}

TEST(jkff_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::jkff ff(sim::clock(sys, 2), sys.high(), sys.high());

   // act
   ss << ff;
   sys.step(2);
   ss << ff;
   sys.step(2);
   ss << ff;
   sys.step(2);
   ss << ff;
   sys.step(2);

   // assert
   ASSERT_EQ(ss.str(), "0010");
}

TEST(jkff_tests, wire_extensions_extend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::jkff(sim::clock(sys, 2), sys.low(), sys.high()).setclk(clk);
   auto ff1 = sim::jkff(sim::clock(sys, 2), sys.high(), sys.low()).setclk(clk);
   sys.step(10);     // ff0.q => 0, ff1.q => 1

   // act
   auto v0 = ff0.extend(4);
   auto v1 = ff1.extend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 1);
}

TEST(jkff_tests, wire_extensions_signextend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::jkff(sim::clock(sys, 2), sys.low(), sys.high()).setclk(clk);
   auto ff1 = sim::jkff(sim::clock(sys, 2), sys.high(), sys.low()).setclk(clk);
   sys.step(10);     // ff0.q => 0, ff1.q => 1

   // act
   auto v0 = ff0.signextend(4);
   auto v1 = ff1.signextend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0000);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b1111);
}

TEST(jkff_tests, wire_extensions_append)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::jkff(sim::clock(sys, 2), sys.low(), sys.high()).setclk(clk);
   auto ff1 = sim::jkff(sim::clock(sys, 2), sys.high(), sys.low()).setclk(clk);
   sys.step(10);     // ff0.q => 0, ff1.q => 1

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = ff0.append(va);
   auto v1 = ff1.append(va);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b11010);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b11011);
}

TEST(jkff_tests, wire_extensions_prepend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::jkff(sim::clock(sys, 2), sys.low(), sys.high()).setclk(clk);
   auto ff1 = sim::jkff(sim::clock(sys, 2), sys.high(), sys.low()).setclk(clk);
   sys.step(10);     // ff0.q => 0, ff1.q => 1

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = ff0.prepend(vp);
   auto v1 = ff1.prepend(vp);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b01101);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b11101);
}

TEST(jkff_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::wireconnector clk(sys);
   sim::wireconnector j(sys);
   sim::wireconnector k(sys);
   sim::jkff ff(clk, j, k);

   // act
   auto ir = ff.generateC()(ff._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, (int)clk.q().id());
   EXPECT_EQ(code,
      "if ((get(4)&get(5)))\n"
      "{\n"
      "   set(6,(1-get(6)));\n"
      "   set(7,get(6));\n"
      "}\n"
      "else\n"
      "{\n"
      "   if ((get(4)&(1-get(5))))\n"
      "   {\n"
      "      set(6,1);\n"
      "      set(7,0);\n"
      "   }\n"
      "   else\n"
      "   {\n"
      "      if (((1-get(4))&get(5)))\n"
      "      {\n"
      "         set(6,0);\n"
      "         set(7,1);\n"
      "      }\n"
      "   }\n"
      "}\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}
