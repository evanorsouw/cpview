
#include "gtest/gtest.h"
#include "wirestate.h"

using namespace sim;

static void verifyState(wirestate state, bool islow, bool ishigh, bool isundef, bool isshort, bool isopen, bool isrising, bool isfalling, bool isactive)
{
    EXPECT_EQ(state.isLogicLow(), islow);
    EXPECT_EQ(state.isLogicHigh(), ishigh);
    EXPECT_EQ(state.isLogicUndefined(), isundef);
    EXPECT_EQ(state.isShort(), isshort);
    EXPECT_EQ(state.isOpen(), isopen);
    EXPECT_EQ(state.isRising(), isrising);
    EXPECT_EQ(state.isFalling(), isfalling);
    EXPECT_EQ(state.isActive(), isactive);
}

TEST(wirestate_tests, construct_bool)
{
    // act
    sim::wirestate io1(false);
    sim::wirestate io2(true);

    // assert
    verifyState(io1, 1, 0, 0, 0, 0, 0, 0, 1);
    verifyState(io2, 0, 1, 0, 0, 0, 0, 0, 1);
}

TEST(wirestate_tests, high)
{
    // act
    auto io = wirestate::high();

    // assert
    verifyState(io, 0, 1, 0, 0, 0, 0, 0, 1);
}

TEST(wirestate_tests, low)
{
    // act
    auto io = wirestate::low();

    // assert
    verifyState(io, 1, 0, 0, 0, 0, 0, 0, 1);
}

TEST(wirestate_tests, undefined)
{
    // act
    auto io = wirestate::undefined();

    // assert
    verifyState(io, 0, 0, 1, 0, 0, 0, 0, 1);
}

TEST(wirestate_tests, shorted)
{
    // act
    auto io = wirestate::shorted();

    // assert
    verifyState(io, 0, 0, 1, 1, 0, 0, 0, 1);
}

TEST(wirestate_tests, open)
{
    // act
    auto io = wirestate::open();

    // assert
    verifyState(io, 0, 0, 1, 0, 1, 0, 0, 0);
}

TEST(wirestate_tests, logicstate)
{
    // act
    auto s1 = wirestate::logicstate(-1,true);
    auto s2 = wirestate::logicstate(0,false);
    auto s3 = wirestate::logicstate(1);

    // assert
    verifyState(s1, 0, 0, 1, 0, 0, 0, 0, 1);
    verifyState(s2, 1, 0, 0, 0, 0, 0, 0, 0);
    verifyState(s3, 0, 1, 0, 0, 0, 0, 0, 1);
}

TEST(wirestate_tests, combine)
{
    auto A0 = wirestate::low();
    auto A1 = wirestate::high();
    auto P0 = wirestate::low(false);
    auto P1 = wirestate::high(false);
    auto open = wirestate::open();
    auto shorted = wirestate::shorted();
    auto undef = wirestate::undefined();

    EXPECT_EQ(A0.combine(A0), A0);
    EXPECT_EQ(A0.combine(A1), shorted);
    EXPECT_EQ(A0.combine(P0), A0);
    EXPECT_EQ(A0.combine(P1), A0);
    EXPECT_EQ(A0.combine(open), A0);
    EXPECT_EQ(A0.combine(shorted), shorted);

    EXPECT_EQ(A1.combine(A0), shorted);
    EXPECT_EQ(A1.combine(A1), A1);
    EXPECT_EQ(A1.combine(P0), A1);
    EXPECT_EQ(A1.combine(P1), A1);
    EXPECT_EQ(A1.combine(open), A1);
    EXPECT_EQ(A1.combine(shorted), shorted);

    EXPECT_EQ(P0.combine(A0), A0);
    EXPECT_EQ(P0.combine(A1), A1);
    EXPECT_EQ(P0.combine(P0), P0);
    EXPECT_EQ(P0.combine(P1), undef);
    EXPECT_EQ(P0.combine(open), P0);
    EXPECT_EQ(P0.combine(shorted), shorted);

    EXPECT_EQ(P1.combine(A0), A0);
    EXPECT_EQ(P1.combine(A1), A1);
    EXPECT_EQ(P1.combine(P0), undef);
    EXPECT_EQ(P1.combine(P1), P1);
    EXPECT_EQ(P1.combine(open), P1);
    EXPECT_EQ(P1.combine(shorted), shorted);

    EXPECT_EQ(open.combine(A0), A0);
    EXPECT_EQ(open.combine(A1), A1);
    EXPECT_EQ(open.combine(P0), P0);
    EXPECT_EQ(open.combine(P1), P1);
    EXPECT_EQ(open.combine(open), open);
    EXPECT_EQ(open.combine(shorted), shorted);

    EXPECT_EQ(shorted.combine(A0), shorted);
    EXPECT_EQ(shorted.combine(A1), shorted);
    EXPECT_EQ(shorted.combine(P0), shorted);
    EXPECT_EQ(shorted.combine(P1), shorted);
    EXPECT_EQ(shorted.combine(open), shorted);
    EXPECT_EQ(shorted.combine(shorted), shorted);
}

TEST(wirestate_tests, transitionSet)
{
    verifyState(wirestate::low().transitionSet(), 1, 0, 0, 0, 0, 0, 1, 1);
    verifyState(wirestate::high().transitionSet(), 0, 1, 0, 0, 0, 1, 0, 1);
    verifyState(wirestate::low(false).transitionSet(), 1, 0, 0, 0, 0, 0, 1, 0);
    verifyState(wirestate::high(false).transitionSet(), 0, 1, 0, 0, 0, 1, 0, 0);
}

TEST(wirestate_tests, transitionClear)
{
    verifyState(wirestate::low().transitionSet().transitionCleared(), 1, 0, 0, 0, 0, 0, 0, 1);
}

TEST(wirestate_tests, inverted)
{
    EXPECT_EQ(wirestate::low(1).inverted(), wirestate::high());
    EXPECT_EQ(wirestate::low(0).inverted(0), wirestate::high(0));
    EXPECT_EQ(wirestate::low(0).inverted(1), wirestate::high(1));
    EXPECT_EQ(wirestate::high(1).inverted(), wirestate::low());
    EXPECT_EQ(wirestate::high(0).inverted(0), wirestate::low(0));
    EXPECT_EQ(wirestate::high(0).inverted(1), wirestate::low(1));
    EXPECT_EQ(wirestate::undefined(0).inverted(), wirestate::undefined(1));
    EXPECT_EQ(wirestate::undefined(1).inverted(), wirestate::undefined(1));
    EXPECT_EQ(wirestate::undefined().inverted(0), wirestate::undefined(0));
}

TEST(wirestate_tests, anded)
{
    EXPECT_EQ(wirestate::low().anded(wirestate::low()), wirestate::low());
    EXPECT_EQ(wirestate::high().anded(wirestate::low()), wirestate::low());
    EXPECT_EQ(wirestate::low().anded(wirestate::high()), wirestate::low());
    EXPECT_EQ(wirestate::high().anded(wirestate::high()), wirestate::high());
    EXPECT_EQ(wirestate::undefined().anded(wirestate::high()), wirestate::undefined());
    EXPECT_EQ(wirestate::low().anded(wirestate::undefined()), wirestate::low());
}

TEST(wirestate_tests, ored)
{
    EXPECT_EQ(wirestate::low().ored(wirestate::low()), wirestate::low());
    EXPECT_EQ(wirestate::high().ored(wirestate::low()), wirestate::high());
    EXPECT_EQ(wirestate::low().ored(wirestate::high()), wirestate::high());
    EXPECT_EQ(wirestate::high().ored(wirestate::high()), wirestate::high());
    EXPECT_EQ(wirestate::undefined().ored(wirestate::high()), wirestate::high());
    EXPECT_EQ(wirestate::low().ored(wirestate::undefined()), wirestate::undefined());
}

TEST(wirestate_tests, xored)
{
    EXPECT_EQ(wirestate::low().xored(wirestate::low()), wirestate::low());
    EXPECT_EQ(wirestate::high().xored(wirestate::low()), wirestate::high());
    EXPECT_EQ(wirestate::low().xored(wirestate::high()), wirestate::high());
    EXPECT_EQ(wirestate::high().xored(wirestate::high()), wirestate::low());
    EXPECT_EQ(wirestate::undefined().xored(wirestate::high()), wirestate::undefined());
    EXPECT_EQ(wirestate::low().xored(wirestate::undefined()), wirestate::undefined());
}

TEST(wirestate_tests, assignment)
{
    auto verify = [](wirestate oldstate, wirestate newstate, wirestate expectedstate) {
        oldstate = newstate;
        EXPECT_EQ(oldstate, expectedstate);
    };

    verify(wirestate::low(), wirestate::high(), wirestate::high().transitionSet());
    verify(wirestate::low().transitionSet(), wirestate::low(), wirestate::low());
    verify(wirestate::low(), wirestate::low().transitionSet(), wirestate::low());

    verify(wirestate::high(), wirestate::low(), wirestate::low().transitionSet());
    verify(wirestate::high().transitionSet(), wirestate::high(), wirestate::high());
    verify(wirestate::high(), wirestate::high().transitionSet(), wirestate::high());

    verify(wirestate::low(false), wirestate::high(true).transitionSet(), wirestate::high(true).transitionSet());
    verify(wirestate::low(true), wirestate::high(false).transitionSet(), wirestate::high(false).transitionSet());

    verify(wirestate::high(false), wirestate::low(true).transitionSet(), wirestate::low(true).transitionSet());
    verify(wirestate::high(true), wirestate::low(false).transitionSet(), wirestate::low(false).transitionSet());

    verify(wirestate::undefined(false), wirestate::low(true).transitionSet(), wirestate::low(true).transitionCleared());
    verify(wirestate::high(true), wirestate::undefined(false).transitionSet(), wirestate::undefined(false).transitionCleared());
}

TEST(wirestate_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::wirestate w0 = wirestate::low();
    sim::wirestate w1 = wirestate::high();
    sim::wirestate wu = wirestate::undefined();

    // act
    ss << w0 << w1 << wu;

    // assert
    ASSERT_EQ(ss.str(), "01?");
}
