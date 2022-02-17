
#include <memory>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "clock.h"
#include "input.h"
#include "dff.h"
#include "system.h"
#include "testhelper.h"

using namespace sim;

static void verifyProcess(wirestate ffinitstate, wirestate dstate, std::string expected)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::dff ff(clk, sys.createwire(dstate));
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

TEST(dff_tests, process)
{
    verifyProcess(wirestate::low(), wirestate::low(), "llllllll");
    verifyProcess(wirestate::low(), wirestate::high(), "llHhhhhh");
    verifyProcess(wirestate::high(), wirestate::low(), "hhLlllll");
    verifyProcess(wirestate::high(), wirestate::high(), "hhhhhhhh");
    verifyProcess(wirestate::low(), wirestate::undefined(), "ll??????");
    verifyProcess(wirestate::high(), wirestate::undefined(), "hh??????");
}

TEST(dff_tests, toggle)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::dff ff(clk);
    ff.setd(ff.nq());

    // act
    std::vector<wirestate> states;
    for (int i = 0; i < 20; ++i)
    {
        sys.step(1);
        states.push_back(ff.q().state());
    }

    // assert
    EXPECT_THAT(wirestateToString(states), testing::Eq("llHhhLllHhhLllHhhLll"));
}

TEST(dff_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::dff ff(sim::clock(sys, 2));
    ff.setd(ff.nq());

    // act
    ss << ff;
    sys.step(2);
    ss << ff;
    sys.step(2);
    ss << ff;
    sys.step(2);
    ss << ff;

    // assert
    ASSERT_EQ(ss.str(), "0010");
}
