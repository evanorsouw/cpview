#include <memory>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "clock.h"
#include "input.h"
#include "tff.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "wireconnector.h"

using namespace sim;

static void verifyProcess(wirestate ffinitstate, wirestate tstate, std::string expected)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);
   sim::tff ff(clk, sys.createwire(tstate));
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

TEST(tff_tests, process)
{
   verifyProcess(wirestate::low(), wirestate::low(), "llllllll");
   verifyProcess(wirestate::low(), wirestate::high(), "llLhhHll");
   verifyProcess(wirestate::high(), wirestate::low(), "hhhhhhhh");
   verifyProcess(wirestate::high(), wirestate::high(), "hhHllLhh");
}

TEST(tff_tests, process_t_undefined_low_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::low);
   sim::clock clk(sys, 3);
   sim::tff ff(clk, sys.createwire(wirestate::high()));
   sys.stepRisingEdges(clk, 2);  // 2 clocks this means Q = high

   // act
   ff.sett(sys.undefined());
   sys.stepRisingEdges(clk, 1);

   // assert
   EXPECT_EQ(ff.q().state().logicstate(), 1);
   EXPECT_EQ(ff.nq().state().logicstate(), 0);
}

TEST(tff_tests, process_t_undefined_random_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::random);
   sim::clock clk(sys, 3);
   sim::tff ff(clk, sys.createwire(wirestate::high()));
   sys.stepRisingEdges(clk, 2);

   std::map<int, int> states;
   // act
   ff.sett(sys.undefined());
   for (int i = 0; i < 100; ++i)
   {
      sys.stepRisingEdges(clk, 1);
      states[ff.q().state().logicstate()]++;
   }

   // assert
   EXPECT_TRUE(states[0] > 1);
   EXPECT_TRUE(states[1] > 1);
}

TEST(tff_tests, process_t_undefined_exception_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::exception);
   sim::clock clk(sys, 3);
   sim::tff ff(clk, sys.createwire(wirestate::high()));

   // act/assert
   ff.sett(sys.undefined());
   EXPECT_THROW(sys.stepRisingEdges(clk, 2), std::runtime_error);
}

TEST(tff_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::tff ff(sim::clock(sys, 2), sys.high());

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

TEST(tff_tests, wire_extensions_extend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::tff(clk, sys.low());
   auto ff1 = sim::tff(clk, sys.high());
   sys.step(3);      // ff0.q = 0, ff1.q = 1

   // act
   auto v0 = ff0.extend(4);
   auto v1 = ff1.extend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0000);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0001);
}

// signextend behavior
TEST(tff_tests, wire_extensions_signextend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::tff(clk, sys.low());
   auto ff1 = sim::tff(clk, sys.high());
   sys.step(3);      // ff0.q = 0, ff1.q = 1

   // act
   auto v0 = ff0.signextend(4);
   auto v1 = ff1.signextend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0000);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b1111);
}

TEST(tff_tests, wire_extensions_append)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::tff(clk, sys.low());
   auto ff1 = sim::tff(clk, sys.high());
   sys.step(3);      // ff0.q = 0, ff1.q = 1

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

TEST(tff_tests, wire_extensions_prepend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::tff(clk, sys.low());
   auto ff1 = sim::tff(clk, sys.high());
   sys.step(3);      // ff0.q = 0, ff1.q = 1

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

TEST(tff_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::wireconnector clk(sys);
   sim::wireconnector t(sys);
   sim::tff ff(clk, t);

   // act
   auto ir = ff.generateC()(ff._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, (int)clk.q().id());
   EXPECT_EQ(code,
      "if (get(4))\n"
      "{\n"
      "   set(5,get(6));\n"
      "   set(6,(1-get(6)));\n"
      "}\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}
