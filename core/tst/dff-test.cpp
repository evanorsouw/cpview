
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

static void verifyProcess(wirestate dstate, std::string expected)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::dff ff(sys, clk, sys.createwire(dstate));

    auto expectedStates = sim::stringToWirestate(expected);

    // act
    std::vector<wirestate> states;
    for (int i = 0; i < 8; ++i)
    {
        sys.step(1);
        states.push_back(ff.q().state());
    }

    // assert
    EXPECT_THAT(states, testing::ElementsAreArray(expectedStates));
}

TEST(dff_tests, process)
{
    verifyProcess(wirestate::low(), "llllllll");
    verifyProcess(wirestate::high(), "lllHhhhh");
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
