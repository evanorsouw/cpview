
#include <memory>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "clock.h"
#include "input.h"
#include "jkff.h"
#include "system.h"
#include "testhelper.h"

using namespace sim;

static void verifyProcess(wirestate ffinitstate, wirestate jstate, wirestate kstate, std::string expected)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::jkff ff(sys, clk, sys.createwire(jstate), sys.createwire(kstate));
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

TEST(jkff_tests, process)
{
    verifyProcess(wirestate::low(), wirestate::low(), wirestate::low(), "llllllll");
    verifyProcess(wirestate::high(), wirestate::low(), wirestate::low(), "hhhhhhhh");
    verifyProcess(wirestate::low(), wirestate::high(), wirestate::low(), "lllHhhhh");
    verifyProcess(wirestate::high(), wirestate::high(), wirestate::low(), "hhhhhhhh");
    verifyProcess(wirestate::low(), wirestate::low(), wirestate::high(), "llllllll");
    verifyProcess(wirestate::high(), wirestate::low(), wirestate::high(), "hhhLllll");
    verifyProcess(wirestate::low(), wirestate::high(), wirestate::high(), "lllHhhLl");
    verifyProcess(wirestate::high(), wirestate::high(), wirestate::high(), "hhhLllHh");
    verifyProcess(wirestate::low(), wirestate::undefined(), wirestate::low(), "lllxxxxx");
    verifyProcess(wirestate::low(), wirestate::undefined(), wirestate::high(), "lllxxxxx");
    verifyProcess(wirestate::high(), wirestate::low(), wirestate::undefined(), "hhhxxxxx");
    verifyProcess(wirestate::high(), wirestate::high(), wirestate::undefined(), "hhhxxxxx");
}

TEST(jkff_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::jkff ff(sys, sim::clock(sys, 2), sys.high(), sys.high());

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

