
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "driver.h"
#include "vector.h"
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

TEST(driver_tests, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   sim::driver drv(sim::vector::fromLiteral(sys, 4, 0b1010));
   drv.setoe(sys.high());
   sys.stepTillStable();

   // act
   auto v = drv.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001010);
}

TEST(driver_tests, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   sim::driver drv(sim::vector::fromLiteral(sys, 4, 0b1010));
   drv.setoe(sys.high());
   sys.stepTillStable();

   // act
   auto v = drv.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111010);
}

TEST(driver_tests, vector_extensions_append)
{
   // arrange
   sim::system sys;
   sim::driver drv(sim::vector::fromLiteral(sys, 4, 0b0011));
   drv.setoe(sys.high());
   sys.stepTillStable();

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = drv.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(driver_tests, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   sim::driver drv(sim::vector::fromLiteral(sys, 4, 0b0011));
   drv.setoe(sys.high());
   sys.stepTillStable();

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = drv.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(driver_tests, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   sim::driver drv(sim::vector::fromLiteral(sys, 8, 0b10110011));
   drv.setoe(sys.high());
   sys.stepTillStable();

   // act
   auto v1 = drv.sub(0, 4);
   auto v2 = drv.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}
