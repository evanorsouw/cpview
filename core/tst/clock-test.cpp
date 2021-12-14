
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "clock.h"
#include "system.h"

using namespace sim;

static void verifyProcess(uint32_t interval, std::string expected)
{
    // arrange
    sim::system sys;
    sim::clock clk(sys, interval);
    sys.step(1);

    std::vector<wirestate> expectedStates;
    for (auto it = expected.begin(); it != expected.end(); ++it)
    {
        switch (*it)
        {
        case 'x':
            expectedStates.push_back(wirestate::undefined());
            break;
        case 'l':
            expectedStates.push_back(wirestate::low());
            break;
        case 'h':
            expectedStates.push_back(wirestate::high());
            break;
        case 'L':
            expectedStates.push_back(wirestate::low().transitionSet());
            break;
        case 'H':
            expectedStates.push_back(wirestate::high().transitionSet());
            break;
        }
    }

    // act
    std::vector<wirestate> states;
    for (int i = 0; i < interval * 4; ++i)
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
    verifyProcess(3, "llHLlHLlHLlH");
    verifyProcess(4, "xllHhLlHhLlHhLlH");
    verifyProcess(5, "xlllHhLllHhLllHhLllH");
}

