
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
    sim::dff ff(sys, clk, sys.createwire(dstate));
    sys.setwirestate(ff.q(), ffinitstate, 0);
    sys.setwirestate(ff.nq(), ffinitstate.inverted(), 0);

    auto expectedQStates = sim::stringToWirestate(expected, false);
    auto expectedNQStates = sim::stringToWirestate(expected, true);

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
    EXPECT_THAT(qStates, testing::ElementsAreArray(expectedQStates));
    EXPECT_THAT(nqStates, testing::ElementsAreArray(expectedNQStates));
}

TEST(dff_tests, process)
{
    verifyProcess(wirestate::low(), wirestate::low(), "llllllll");
    verifyProcess(wirestate::low(), wirestate::high(), "lllHhhhh");
    verifyProcess(wirestate::high(), wirestate::low(), "hhhLllll");
    verifyProcess(wirestate::high(), wirestate::high(), "hhhhhhhh");
    verifyProcess(wirestate::low(), wirestate::undefined(), "lllxxxxx");
    verifyProcess(wirestate::high(), wirestate::undefined(), "hhhxxxxx");
}

TEST(dff_tests, toggle)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::dff ff(sys, clk);
    ff.setd(ff.nq());

    // act
    std::vector<wirestate> states;
    for (int i = 0; i < 8; ++i)
    {
        sys.step(3);
        states.push_back(ff.q().state());
    }

    // assert
    EXPECT_THAT(states, testing::ElementsAreArray(stringToWirestate("lHLHLHLH")));
}

TEST(dff_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::dff ff(sys, sim::clock(sys, 2));
    ff.setd(ff.nq());

    // act
    ss << ff;
    sys.step(2);
    ss << ff;
    sys.step(2);
    ss << ff;
    sys.step(2);
    ss << ff;
    sys.step(2);

    // assert
    ASSERT_EQ(ss.str(), "?010");
}
