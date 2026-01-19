
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "driver.h"

using namespace sim;

void verifyDriverState(wire w, outputtype type, wirestate oestate, wirestate expectedDriverState)
{
   // arrange
   auto sys = sim::system(w.system());
   driver drv(w, type);
   drv.setoe(sys.createwire(oestate));

   // act
   sys.stepTillStable();

   // assert
   ASSERT_EQ(drv[0].state(), expectedDriverState);
}

TEST(driver_tests, out)
{
   sim::system sys;

   verifyDriverState(sys.low(), outputtype::PullDown, wirestate::low(), wirestate::open());
   verifyDriverState(sys.high(), outputtype::PullUp, wirestate::low(), wirestate::open());
   verifyDriverState(sys.undefined(), outputtype::PushPull, wirestate::low(), wirestate::open());

   verifyDriverState(sys.low(), outputtype::PullDown, wirestate::high(), wirestate::low(false));
   verifyDriverState(sys.low(), outputtype::PullUp, wirestate::high(), wirestate::low(true));
   verifyDriverState(sys.low(), outputtype::PushPull, wirestate::high(), wirestate::low(true));

   verifyDriverState(sys.high(), outputtype::PullDown, wirestate::high(), wirestate::high(true));
   verifyDriverState(sys.high(), outputtype::PullUp, wirestate::high(), wirestate::high(false));
   verifyDriverState(sys.high(), outputtype::PushPull, wirestate::high(), wirestate::high(true));
}
