
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "input.h"
#include "logic_operators.h"
#include "lxnor.h"
#include "system.h"
#include "wireconnector.h"

using namespace sim;

TEST(lxnor_tests, construct_count)
{
   // arrange
   sim::system sys;

   // act
   sim::lxnor gate1(sys, 2);
   sim::lxnor gate2(sys, "aap", 2);

   // assert
   ASSERT_THAT(gate1.name(), testing::StartsWith("unnamed"));
   ASSERT_EQ(gate1.getninputs(), 2u);
   EXPECT_EQ(gate1.getinput(0).id(), sys.undefined().id());
   EXPECT_EQ(gate1.getinput(1).id(), sys.undefined().id());
   ASSERT_EQ(gate1.getnoutputs(), 1u);
   ASSERT_EQ(gate2.name(), "aap");
}

TEST(lxnor_tests, construct_wires)
{
   // arrange
   sim::system sys;

   auto i1 = sys.low();
   auto i2 = sys.high();

   // act
   sim::lxnor gate1(i1, i2);
   sim::lxnor gate2("aap", i1, i2);

   // assert
   ASSERT_THAT(gate1.name(), testing::StartsWith("unnamed"));
   ASSERT_EQ(gate1.getninputs(), 2u);
   EXPECT_EQ(gate1.getinput(0).id(), sys.low().id());
   EXPECT_EQ(gate1.getinput(1).id(), sys.high().id());
   ASSERT_EQ(gate1.getnoutputs(), 1u);
   ASSERT_EQ(gate2.name(), "aap");
}

TEST(lxnor_tests, construct_initializer_list)
{
   // arrange
   sim::system sys;

   auto i1 = sys.low();
   auto i2 = sys.high();

   // act
   sim::lxnor gate1({ i2, i1 });
   sim::lxnor gate2("aap", { i2, i1 });

   // assert
   ASSERT_THAT(gate1.name(), testing::StartsWith("unnamed"));
   ASSERT_EQ(gate1.getninputs(), 2u);
   EXPECT_EQ(gate1.getinput(0).id(), sys.low().id());
   EXPECT_EQ(gate1.getinput(1).id(), sys.high().id());
   ASSERT_EQ(gate1.getnoutputs(), 1u);
   ASSERT_EQ(gate2.name(), "aap");
}

TEST(lxnor_tests, construct_vector)
{
   // arrange
   sim::system sys;

   auto i1 = sys.low();
   auto i2 = sys.high();
   auto vec = sim::vector(i2, i1);

   // act
   sim::lxnor gate1(vec);
   sim::lxnor gate2("aap", vec);

   // assert
   ASSERT_THAT(gate1.name(), testing::StartsWith("unnamed"));
   ASSERT_EQ(gate1.getninputs(), 2u);
   EXPECT_EQ(gate1.getinput(0).id(), sys.low().id());
   EXPECT_EQ(gate1.getinput(1).id(), sys.high().id());
   ASSERT_EQ(gate1.getnoutputs(), 1u);
   ASSERT_EQ(gate2.name(), "aap");
}

static void verifyProcess(wirestate s1, wirestate s2, wirestate s3, wirestate expectedState)
{
   // arrange
   sim::system sys;

   sim::input i1(sys, s1);
   sim::input i2(sys, s2);
   sim::input i3(sys, s3);
   sim::lxnor gate(i1, i2, i3);
   sys.step(1);

   // act
   sys.step(1);

   // assert
   EXPECT_EQ(sys.getwirestate(gate.q()).transitionCleared(), expectedState);
}

TEST(lxnor_tests, process)
{
   verifyProcess(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::high());
   verifyProcess(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
   verifyProcess(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
   verifyProcess(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::high());
   verifyProcess(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::low());
   verifyProcess(wirestate::high(), wirestate::low(), wirestate::high(), wirestate::high());
   verifyProcess(wirestate::low(), wirestate::high(), wirestate::high(), wirestate::high());
   verifyProcess(wirestate::high(), wirestate::high(), wirestate::high(), wirestate::low());
}

TEST(lxnor_tests, process_latency)
{
   // arrange
   sim::system sys;
   sim::input i1(sys, wirestate::low());
   sim::input i2(sys, wirestate::high());
   sim::lxnor gate(i1, i2);
   gate.setlatency(3);
   sys.step(1);

   // act
   sys.step(1);
   auto s1 = sys.getwirestate(gate);
   sys.step(1);
   auto s2 = sys.getwirestate(gate);
   sys.step(1);
   auto s3 = sys.getwirestate(gate);

   // assert
   EXPECT_EQ(s1, wirestate::undefined());
   EXPECT_EQ(s2, wirestate::undefined());
   EXPECT_EQ(s3, wirestate::low());
}

static void verifyOperatorAnd(wirestate s1, wirestate s2, wirestate s3, wirestate expectedState)
{
   // arrange
   sim::system sys;
   sim::input i1(sys, s1);
   sim::input i2(sys, s2);
   sim::input i3(sys, s3);
   sim::lxnor gate(i1, i2);

   // act
   auto w = gate & i3;

   sys.stepTillStable();
   auto ws = w.state();

   // assert
   EXPECT_EQ(ws, expectedState);
}

TEST(lxnor_tests, operator_and)
{
   verifyOperatorAnd(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::low());
   verifyOperatorAnd(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
   verifyOperatorAnd(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
   verifyOperatorAnd(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::low());
   verifyOperatorAnd(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::high());
   verifyOperatorAnd(wirestate::high(), wirestate::low(), wirestate::high(), wirestate::low());
   verifyOperatorAnd(wirestate::low(), wirestate::high(), wirestate::high(), wirestate::low());
   verifyOperatorAnd(wirestate::high(), wirestate::high(), wirestate::high(), wirestate::high());
}

static void verifyOperatorOr(wirestate s1, wirestate s2, wirestate s3, wirestate expectedState)
{
   // arrange
   sim::system sys;
   sim::input i1(sys, s1);
   sim::input i2(sys, s2);
   sim::input i3(sys, s3);
   sim::lxnor gate(i1, i2);

   // act
   auto w = gate | i3;

   sys.stepTillStable();
   auto ws = w.state();

   // assert
   EXPECT_EQ(ws, expectedState);
}

TEST(lxnor_tests, operator_or)
{
   verifyOperatorOr(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::high());
   verifyOperatorOr(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
   verifyOperatorOr(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
   verifyOperatorOr(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::high());
   verifyOperatorOr(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::high());
   verifyOperatorOr(wirestate::high(), wirestate::low(), wirestate::high(), wirestate::high());
   verifyOperatorOr(wirestate::low(), wirestate::high(), wirestate::high(), wirestate::high());
   verifyOperatorOr(wirestate::high(), wirestate::high(), wirestate::high(), wirestate::high());
}

static void verifyOperatorXor(wirestate s1, wirestate s2, wirestate s3, wirestate expectedState)
{
   // arrange
   sim::system sys;
   sim::input i1(sys, s1);
   sim::input i2(sys, s2);
   sim::input i3(sys, s3);
   sim::lxnor gate(i1, i2);

   // act
   auto w = gate ^ i3;

   sys.step(2);
   auto ws1 = w.state();
   sys.step(1);
   auto ws2 = w.state();

   // assert
   EXPECT_EQ(ws1, wirestate::undefined());
   EXPECT_EQ(ws2, expectedState);
}

TEST(lxnor_tests, operator_xor)
{
   verifyOperatorXor(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::high());
   verifyOperatorXor(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
   verifyOperatorXor(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
   verifyOperatorXor(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::high());
   verifyOperatorXor(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::low());
   verifyOperatorXor(wirestate::high(), wirestate::low(), wirestate::high(), wirestate::high());
   verifyOperatorXor(wirestate::low(), wirestate::high(), wirestate::high(), wirestate::high());
   verifyOperatorXor(wirestate::high(), wirestate::high(), wirestate::high(), wirestate::low());
}

TEST(lxnor_tests, stream_out)
{
   // arrange
   std::stringstream ss;
   sim::system sys;
   sim::input i(sys, wirestate::low());
   sim::lxnor gate(i, sys.high());

   // act
   ss << gate;
   sys.step(1);
   ss << gate;

   i = wirestate::high();
   sys.step(1);
   ss << gate;

   sys.step(1);
   ss << gate;

   // assert
   ASSERT_EQ(ss.str(), "..01");
}

TEST(lxnor_tests, generateC_1_input)
{
   // arrange
   sim::system sys;
   sim::wireconnector i1(sys);
   sim::lxnor gate({ i1 });

   // act
   auto ir = gate.generateC()(gate._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code, "set(4,(1-(get(3))));");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(lxnor_tests, generateC_multiple_inputs)
{
   // arrange
   sim::system sys;
   sim::wireconnector i1(sys);
   sim::wireconnector i2(sys);
   sim::wireconnector i3(sys);
   sim::lxnor gate(i1, i2, i3);

   // act
   auto ir = gate.generateC()(gate._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code, "set(6,(1-(get(3)^get(4)^get(5))));");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}
