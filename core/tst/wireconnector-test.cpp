
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "input.h"
#include "testhelper.h"
#include "vector.h"
#include "wireconnector.h"


using namespace sim;


TEST(wireconnector_tests, construction_default)
{
   // arrange
   sim::system sys;

   // act
   wireconnector wc(sys);

   // assert
   EXPECT_EQ(wc.name(), "unnamed0000");
   EXPECT_EQ(wc.in(), sys.undefined());
   EXPECT_TRUE(wc.q().state().isUndefined());
}

TEST(wireconnector_tests, construction_with_name)
{
   // arrange
   sim::system sys;

   // act
   wireconnector wc(sim::system(), "test");

   // assert
   EXPECT_EQ(wc.name(), "test");
   EXPECT_EQ(wc.in(), sys.undefined());
   EXPECT_TRUE(wc.q().state().isUndefined());
}


TEST(wireconnector_tests, connect)
{
   // arrange
   sim::system sys;
   wireconnector wc(sys);
   wc.connect(sys.low());
   sys.stepTillStable();

   // act
   wc.connect(sys.high());
   sys.stepTillStable();

   auto s = wc.q().state();

   // assert 
   EXPECT_TRUE(s.isLogicHigh());
}

TEST(wireconnector_tests, reconnect)
{
   // arrange
   sim::system sys;
   wireconnector wc(sys);
   wc.connect(sys.high());

   // act
   wc.connect(sys.low());

   sys.stepTillStable();
   auto s = wc.q().state();

   // assert 
   EXPECT_TRUE(s.isLogicLow());
}

TEST(wireconnector_tests, generateC_unconnected)
{
   // arrange
   sim::system sys;
   sim::wireconnector con(sys);

   // act
   auto ir = con.generateC()(con._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code, "set(3,get(2));");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(wireconnector_tests, generateC_connected)
{
   // arrange
   sim::system sys;
   sim::wireconnector conin(sys);
   sim::wireconnector con(sys);
   con.connect(conin);

   // act
   auto ir = con.generateC()(con._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code, "set(4,get(3));");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(wireconnector_tests, wire_extensions_extend)
{
   // arrange
   sim::system sys;
   auto wc0 = sim::wireconnector(sys);
   auto wc1 = sim::wireconnector(sys);
   wc0.connect(sys.low());
   wc1.connect(sys.high());
   sys.stepTillStable();

   // act
   auto v0 = wc0.extend(4);
   auto v1 = wc1.extend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0000);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0001);
}

TEST(wireconnector_tests, wire_extensions_signextend)
{
   // arrange
   sim::system sys;
   auto wc0 = sim::wireconnector(sys);
   auto wc1 = sim::wireconnector(sys);
   wc0.connect(sys.low());
   wc1.connect(sys.high());
   sys.stepTillStable();

   // act
   auto v0 = wc0.signextend(4);
   auto v1 = wc1.signextend(4);

   // assert
   EXPECT_EQ(v0.size(), 4u);
   EXPECT_EQ(v0.getvalue().value(), 0b0000);
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b1111);
}

TEST(wireconnector_tests, wire_extensions_append)
{
   // arrange
   sim::system sys;
   auto wc0 = sim::wireconnector(sys);
   auto wc1 = sim::wireconnector(sys);
   wc0.connect(sys.low());
   wc1.connect(sys.high());
   sys.stepTillStable();

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = wc0.append(va);
   auto v1 = wc1.append(va);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b11010);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b11011);
}

TEST(wireconnector_tests, wire_extensions_prepend)
{
   // arrange
   sim::system sys;
   auto wc0 = sim::wireconnector(sys);
   auto wc1 = sim::wireconnector(sys);
   wc0.connect(sys.low());
   wc1.connect(sys.high());
   sys.stepTillStable();

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v0 = wc0.prepend(vp);
   auto v1 = wc1.prepend(vp);

   // assert
   EXPECT_EQ(v0.size(), 5u);
   EXPECT_EQ(v0.getvalue().value(), 0b01101);
   EXPECT_EQ(v1.size(), 5u);
   EXPECT_EQ(v1.getvalue().value(), 0b11101);
}