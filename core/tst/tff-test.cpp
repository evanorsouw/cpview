#include <memory>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "clock.h"
#include "input.h"
#include "tff.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"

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
   verifyProcess(wirestate::low(), wirestate::undefined(), "......ll");
   verifyProcess(wirestate::high(), wirestate::undefined(), "......hh");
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
