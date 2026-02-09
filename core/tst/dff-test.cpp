#include <memory>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "clock.h"
#include "input.h"
#include "dff.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "wireconnector.h"

using namespace sim;

static void verifyProcess(wirestate ffinitstate, wirestate dstate, std::string expected)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);
   sim::dff ff(clk, sys.createwire(dstate));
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

TEST(dff_tests, process)
{
   verifyProcess(wirestate::low(), wirestate::low(), "llllllll");
   verifyProcess(wirestate::low(), wirestate::high(), "hhhhhHll");
   verifyProcess(wirestate::high(), wirestate::low(), "lllllLhh");
   verifyProcess(wirestate::high(), wirestate::high(), "hhhhhhhh");
}

TEST(dff_tests, process_d_undefined_low_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::low);
   sim::clock clk(sys, 3);
   sim::dff ff(clk, sys.createwire(wirestate::high()));
   sys.stepRisingEdges(clk, 2);  // Q=high

   // act
   ff.setd(sys.undefined());
   sys.stepRisingEdges(clk, 1);

   // assert
   EXPECT_EQ(ff.q().state().logicstate(), 0);
   EXPECT_EQ(ff.nq().state().logicstate(), 1);
}

TEST(dff_tests, process_d_undefined_random_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::random);
   sim::clock clk(sys, 3);
   sim::dff ff(clk, sys.createwire(wirestate::high()));
   sys.stepRisingEdges(clk, 2);

   std::map<int, int> states;
   // act
   ff.setd(sys.undefined());
   for (int i = 0; i < 100; ++i)
   {
      sys.stepRisingEdges(clk, 1);
      states[ff.q().state().logicstate()]++;
   }

   // assert
   EXPECT_TRUE(states[0] > 1);
   EXPECT_TRUE(states[1] > 1);
}

TEST(dff_tests, process_d_undefined_exception_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::exception);
   sim::clock clk(sys, 3);
   sim::dff ff(clk, sys.createwire(wirestate::high()));

   // act/assert
   ff.setd(sys.undefined());
   EXPECT_THROW(sys.stepRisingEdges(clk,2), std::runtime_error);
}

TEST(dff_tests, toggle)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys, 3);
   sim::dff ff(clk);
   ff.setd(ff.nq());

   // act
   std::vector<wirestate> states;
   for (int i = 0; i < 20; ++i)
   {
      sys.step(1);
      states.push_back(ff.q().state());
   }

   // assert
   EXPECT_THAT(wirestateToString(states), testing::Eq("llLhhHllLhhHllLhhHll"));
}

TEST(dff_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::dff ff(sim::clock(sys, 2));
   ff.setd(ff.nq());

   // act
   ss << ff;
   sys.step(2);
   ss << ff;
   sys.step(2);
   ss << ff;
   sys.step(2);
   ss << ff;

   // assert
   ASSERT_EQ(ss.str(), "0010");
}

TEST(dff_tests, wire_extensions_extend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::dff(clk, sys.low());
   auto ff1 = sim::dff(clk, sys.high());
   sys.step(3);

   // act
   auto v0 = ff0.extend(4);
   auto v1 = ff1.extend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0000);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0001);
}

TEST(dff_tests, wire_extensions_signextend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::dff(clk, sys.low());
   auto ff1 = sim::dff(clk, sys.high());
   sys.step(3);

   // act
   auto v0 = ff0.signextend(4);
   auto v1 = ff1.signextend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0000);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b1111);
}

TEST(dff_tests, wire_extensions_append)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::dff(clk, sys.low());
   auto ff1 = sim::dff(clk, sys.high());
   sys.step(3);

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

TEST(dff_tests, wire_extensions_prepend)
{
   // arrange
   sim::system sys;
   auto clk = sim::clock(sys, 2);
   auto ff0 = sim::dff(clk, sys.low());
   auto ff1 = sim::dff(clk, sys.high());
   sys.step(3);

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

TEST(dff_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::clock clk(sys,2);
   sim::wireconnector d(sys);
   sim::dff ff(clk, d);

   // act
   auto ir = ff.generateC()(ff._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, clk.q().id());
   EXPECT_EQ(code,
      "set(5,get(4));\n"
      "set(6,(1-get(4)));\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}
