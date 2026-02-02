
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "bus.h"
#include "input.h"
#include "vector.h"
#include "vectorconnector.h"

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

TEST(bus_tests, generateC_empty_bus)
{
   // arrange
   sim::system sys;
   auto bus = sim::bus(sys, 3);

   // act
   auto ir = bus.generateC()(bus._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "set(3,0);\n"
      "set(4,0);\n"
      "set(5,0);\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(bus_tests, generateC_1_client)
{
   // arrange
   sim::system sys;
   auto bus = sim::bus(sys, 3);
   sim::vectorconnector bits(sys, 3);
   bus.connect(bits);

   // act
   auto ir = bus.generateC()(bus._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "set(3,get(6));\n"
      "set(4,get(7));\n"
      "set(5,get(8));\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(bus_tests, generateC_multiple_clients)
{
   // arrange
   sim::system sys;
   auto bus = sim::bus(sys, 3);
   sim::vectorconnector bits(sys, 9);
   bus.connect(bits.sub(0,3));
   bus.connect(bits.sub(3,3));
   bus.connect(bits.sub(6,3));

   // act
   auto ir = bus.generateC()(bus._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "set(3,(get(12)|get(9)|get(6)));\n"
      "set(4,(get(13)|get(10)|get(7)));\n"
      "set(5,(get(14)|get(11)|get(8)));\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(bus_tests, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   sim::bus bus(sys, 4);
   bus.connect(sim::vector::fromLiteral(sys, 4, 0b1010));
   sys.stepTillStable();

   // act
   auto v = bus.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001010);
}

TEST(bus_tests, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   sim::bus bus(sys, 4);
   bus.connect(sim::vector::fromLiteral(sys, 4, 0b1010));
   sys.stepTillStable();

   // act
   auto v = bus.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111010);
}

TEST(bus_tests, vector_extensions_append)
{
   // arrange
   sim::system sys;
   sim::bus bus(sys, 4);
   bus.connect(sim::vector::fromLiteral(sys, 4, 0b0011));
   sys.stepTillStable();

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = bus.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(bus_tests, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   sim::bus bus(sys, 4);
   bus.connect(sim::vector::fromLiteral(sys, 4, 0b0011));
   sys.stepTillStable();

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = bus.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(bus_tests, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   sim::bus bus(sys, 8);
   bus.connect(sim::vector::fromLiteral(sys, 8, 0b10110011));
   sys.stepTillStable();

   // act
   auto v1 = bus.sub(0, 4);
   auto v2 = bus.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}
