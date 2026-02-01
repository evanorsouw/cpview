
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "driver.h"
#include "vectorconnector.h"
#include "wireconnector.h"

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

TEST(driver_tests, generateC)
{
   // arrange
   sim::system sys;
   sim::vectorconnector bits(sys, 3);
   sim::wireconnector oe(sys);
   sim::driver drv(bits);
   drv.setoe(oe);

   // act
   auto ir = drv.generateC()(drv._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "if (get(6))\n"
      "{\n"
      "   set(9,get(5));\n"
      "   set(8,get(4));\n"
      "   set(7,get(3));\n"
      "}\n"
      "else\n"
      "{\n"
      "   set(9,0);\n"
      "   set(8,0);\n"
      "   set(7,0);\n"
      "}\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}
