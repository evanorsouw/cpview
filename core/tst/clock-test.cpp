
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "clock.h"
#include "system.h"
#include "testhelper.h"

using namespace sim;

static void verifyProcess(uint32_t interval, std::string expected)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, interval);
    sys.step(1);

    auto expectedStates = stringToWirestate(expected);

    // act
    std::vector<wirestate> states;
    for (auto i = 0u; i < interval * 4; ++i)
    {
        sys.step(1);
        states.push_back(clk.out().state());
    }

    // assert
    EXPECT_THAT(states, testing::ElementsAreArray(expectedStates));
}

TEST(clock_tests, process)
{
    verifyProcess(2, "lHLHLHLH");
    verifyProcess(3, "lHhLHhLHhLHh");
    verifyProcess(4, "llHhLlHhLlHhLlHh");
    verifyProcess(5, "llHhhLlHhhLlHhhLlHhh");
}

TEST(clock_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::clock clk(sys, 4);

    // act
    ss << clk;
    sys.step(2);
    ss << clk;
    sys.step(2);
    ss << clk;
    sys.step(2);
    ss << clk;
    sys.step(2);
    ss << clk;
    sys.step(2);
    ss << clk;

    // assert
    ASSERT_EQ(ss.str(), "?00101");
}
