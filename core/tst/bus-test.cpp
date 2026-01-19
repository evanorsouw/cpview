
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "bus.h"
#include "input.h"

using namespace sim;

static void verifyBusCombine(wirestate s1, wirestate s2, wirestate expectedState)
{
   // arrange
   sim::system sys;
   sim::input i1(sys, s1);
   sim::input i2(sys, s2);
   sim::bus b(sys, 1);

   b.connect({ i1 });
   b.connect({ i2 });

   // act
   auto at = sys.stepTillStable();

   // assert
   ASSERT_EQ(b.q()[0].state(), expectedState);
}

TEST(bus_tests, combine)
{
   verifyBusCombine(wirestate::open(), wirestate::open(), wirestate::open());
   verifyBusCombine(wirestate::open(), wirestate::low(), wirestate::low());
   verifyBusCombine(wirestate::open(), wirestate::high(false), wirestate::high(false));
   verifyBusCombine(wirestate::low(), wirestate::high(), wirestate::shorted());
   verifyBusCombine(wirestate::low(true), wirestate::high(false), wirestate::low());
   verifyBusCombine(wirestate::low(false), wirestate::high(true), wirestate::high());
}
