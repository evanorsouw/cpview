
#include <memory>
#include "gtest/gtest.h"
#include "input.h"
#include "land.h"
#include "system.h"
#include "vector.h"

using namespace sim;

TEST(land_tests, construct_count)
{
    // arrange
    sim::system sys;

    // act
    sim::land gate1(sys, 2);
    sim::land gate2(sys, "aap", 2);

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys.undefined().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys.undefined().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

TEST(land_tests, construct_wires)
{
    // arrange
    sim::system sys;

    auto i1 = sys.low();
    auto i2 = sys.high();

    // act
    sim::land gate1(sys, i1, i2);
    sim::land gate2(sys, "aap", i1, i2);

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys.low().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys.high().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

TEST(land_tests, construct_initializer_list)
{
    // arrange
    sim::system sys;

    auto i1 = sys.low();
    auto i2 = sys.high();

    // act
    sim::land gate1(sys, { i1, i2 });
    sim::land gate2(sys, "aap", { i1, i2 });

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys.low().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys.high().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

TEST(land_tests, construct_vector)
{
    // arrange
    sim::system sys;

    auto i1 = sys.low();
    auto i2 = sys.high();
    auto vec = sim::vector(sys, i1, i2);

    // act
    sim::land gate1(sys, vec);
    sim::land gate2(sys, "aap", vec);

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys.low().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys.high().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

static void verifyProcess(wirestate s1, wirestate s2, wirestate s3, wirestate expectedState)
{
    // arrange
    sim::system sys;
    sim::input i1(sys, s1);
    sim::input i2(sys, s2);
    sim::input i3(sys, s3);
    sim::land gate(sys, i1, i2, i3);
    sys.step(1);

    // act
    sys.step(1);

    // assert
    EXPECT_EQ(sys.getwirestate(gate.out()).transitionCleared(), expectedState);
}

TEST(land_tests, process)
{
    verifyProcess(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyProcess(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyProcess(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
    verifyProcess(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::low());
    verifyProcess(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::low());
    verifyProcess(wirestate::high(), wirestate::low(), wirestate::high(), wirestate::low());
    verifyProcess(wirestate::low(), wirestate::high(), wirestate::high(), wirestate::low());
    verifyProcess(wirestate::high(), wirestate::high(), wirestate::high(), wirestate::high());
}

TEST(land_tests, process_latency)
{
    // arrange
    sim::system sys;
    sim::input i1(sys, wirestate::high());
    sim::input i2(sys, wirestate::high());
    sim::land gate(sys, i1, i2);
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
    EXPECT_EQ(s3, wirestate::high());
}

static void verifyOperatorAnd(wirestate s1, wirestate s2, wirestate s3, wirestate expectedState)
{
    // arrange
    sim::system sys;
    sim::input i1(sys, s1);
    sim::input i2(sys, s2);
    sim::input i3(sys, s3);
    sim::land gate(sys, i1, i2);

    // act
    auto w = gate & i3;

    sys.step(2);
    auto ws1 = w.state();
    sys.step(1);
    auto ws2 = w.state();

    // assert
    EXPECT_EQ(ws1, wirestate::undefined());
    EXPECT_EQ(ws2, expectedState);
}

TEST(land_tests, operator_and)
{
    verifyOperatorAnd(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyOperatorAnd(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyOperatorAnd(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
    verifyOperatorAnd(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::low());
    verifyOperatorAnd(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::low());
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
    sim::land gate(sys, i1, i2);

    // act
    auto w = gate | i3;

    sys.step(2);
    auto ws1 = w.state();
    sys.step(1);
    auto ws2 = w.state();

    // assert
    EXPECT_EQ(ws1, wirestate::undefined());
    EXPECT_EQ(ws2, expectedState);
}

TEST(land_tests, operator_or)
{
    verifyOperatorOr(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::low());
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
    sim::land gate(sys, i1, i2);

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

TEST(land_tests, operator_xor)
{
    verifyOperatorXor(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyOperatorXor(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyOperatorXor(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
    verifyOperatorXor(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::high());
    verifyOperatorXor(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::high());
    verifyOperatorXor(wirestate::high(), wirestate::low(), wirestate::high(), wirestate::high());
    verifyOperatorXor(wirestate::low(), wirestate::high(), wirestate::high(), wirestate::high());
    verifyOperatorXor(wirestate::high(), wirestate::high(), wirestate::high(), wirestate::low());
}

TEST(land_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::input i(sys, wirestate::high());
    sim::land gate(sys, i, sys.high());

    // act
    ss << gate;
    sys.step(1);
    ss << gate;

    i = wirestate::low();
    sys.step(1);
    ss << gate;

    i = wirestate::high();
    sys.step(1);
    ss << gate;

    sys.step(1);
    ss << gate;

    // assert
    ASSERT_EQ(ss.str(), "??101");
}

