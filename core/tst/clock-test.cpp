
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

    // act
    std::vector<wirestate> states;
    for (auto i = 0u; i < interval * 4; ++i)
    {
        sys.step(1);
        states.push_back(clk.out().state());
    }

    // assert
    EXPECT_THAT(wirestateToString(states), testing::Eq(expected));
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
    sys.step(1);
    ss << clk;
    sys.step(1);
    ss << clk;
    sys.step(1);
    ss << clk;
    sys.step(1);
    ss << clk;
    sys.step(1);
    ss << clk;

    // assert
    ASSERT_EQ(ss.str(), "00110");
}
