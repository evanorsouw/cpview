
#include <memory>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "clock.h"
#include "input.h"
#include "tff.h"
#include "system.h"
#include "testhelper.h"

using namespace sim;

static void verifyProcess(wirestate ffinitstate, wirestate tstate, std::string expected)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::tff ff(sys, clk, sys.createwire(tstate));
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

TEST(tff_tests, process)
{
    verifyProcess(wirestate::low(), wirestate::low(), "llllllll");
    verifyProcess(wirestate::low(), wirestate::high(), "lllHhhLl");
    verifyProcess(wirestate::high(), wirestate::low(), "hhhhhhhh");
    verifyProcess(wirestate::high(), wirestate::high(), "hhhLllHh");
    verifyProcess(wirestate::low(), wirestate::undefined(), "lllxxxxx");
    verifyProcess(wirestate::high(), wirestate::undefined(), "hhhxxxxx");
}

TEST(tff_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::tff ff(sys, sim::clock(sys,2), sys.high());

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
