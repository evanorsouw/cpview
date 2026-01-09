
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "input.h"
#include "clock.h"
#include "clockedlatch.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"

using namespace sim;

TEST(clockedlatch, construct)
{
    // arrange
    sim::system sys;
    sim::input clk(sys, wirestate::low());
    sim::vector vec({ sys.low(), sys.low(), sys.high() });

    // act
    sim::clockedlatch lat1(sys, 2);
    sim::clockedlatch lat2(sys, "a1", 3);
    sim::clockedlatch lat3(4, clk);
    sim::clockedlatch lat4("a2", 5, clk);
    sim::clockedlatch lat5(vec);
    sim::clockedlatch lat6("a3", vec);
    sim::clockedlatch lat7(vec, clk);
    sim::clockedlatch lat8("a4", vec, clk);
    sys.stepTillStable();

    // assert
    ASSERT_THAT(lat1.name(), testing::StartsWith("unnamed"));
    ASSERT_EQ(lat1.getnoutputs(), 2);
    ASSERT_EQ(lat1.getninputs(), 3);
    ASSERT_EQ(lat1.getclock().id(), sys.undefined().id());

    ASSERT_EQ(lat2.name(), "a1");
    ASSERT_EQ(lat2.getnoutputs(), 3);
    ASSERT_EQ(lat2.getninputs(), 4);
    ASSERT_EQ(lat2.getclock().id(), sys.undefined().id());
    ASSERT_EQ(lat2.getin()[0].id(), sys.undefined().id());

    ASSERT_THAT(lat3.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat3.getnoutputs(), 4);
    ASSERT_EQ(lat3.getninputs(), 5);
    ASSERT_EQ(lat3.getclock().id(), clk.q().id());
    ASSERT_EQ(lat3.getin()[0].id(), sys.undefined().id());

    ASSERT_EQ(lat4.name(), "a2");
    ASSERT_EQ(lat4.getnoutputs(), 5);
    ASSERT_EQ(lat4.getninputs(), 6);
    ASSERT_EQ(lat4.getclock().id(), clk.q().id());
    ASSERT_EQ(lat4.getin()[0].id(), sys.undefined().id());

    ASSERT_THAT(lat5.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat5.getnoutputs(), 3);
    ASSERT_EQ(lat5.getninputs(), 4);
    ASSERT_EQ(lat5.getclock().id(), sys.undefined().id());
    ASSERT_EQ(lat5.getin()[0].id(), sys.high().id());
    ASSERT_EQ(lat5.getin()[1].id(), sys.low().id());
    ASSERT_EQ(lat5.getin()[2].id(), sys.low().id());

    ASSERT_EQ(lat6.name(), "a3");
    ASSERT_EQ(lat6.getnoutputs(), 3);
    ASSERT_EQ(lat6.getninputs(), 4);
    ASSERT_EQ(lat6.getclock().id(), sys.undefined().id());
    ASSERT_EQ(lat6.getin()[0].id(), sys.high().id());

    ASSERT_THAT(lat7.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat7.getnoutputs(), 3);
    ASSERT_EQ(lat7.getninputs(), 4);
    ASSERT_EQ(lat7.getclock().id(), clk.q().id());
    ASSERT_EQ(lat7.getin()[0].id(), sys.high().id());

    ASSERT_EQ(lat8.name(), "a4");
    ASSERT_EQ(lat8.getnoutputs(), 3);
    ASSERT_EQ(lat8.getninputs(), 4);
    ASSERT_EQ(lat8.getclock().id(), clk.q().id());
    ASSERT_EQ(lat8.getin()[0].id(), sys.high().id());
}

TEST(clockedlatch, clock)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::vector vec(sys, 4);
    sim::clockedlatch lat(vec, clk);

    // act
    std::vector<int64_t> states;
    for (int i = 0; i < 16; ++i)
    {
        vec.setvalue(i);
        lat.setin(vec);
        sys.step(1);
        auto v = lat.q().getvalue();
        states.push_back(v.has_value() ? (int64_t)(v.value()) : -1);
    }

    // assert
    ASSERT_THAT(states, testing::ElementsAreArray({-1,-1,1,1,1,4,4,4,7,7,7,10,10,10,13,13}));
}

TEST(clockedlatch, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::clockedlatch latch(sim::vector(sys, 4).setvalue(13), sim::clock(sys, 2));

    sys.step(5);

    // act
    ss << latch;

    // assert
    ASSERT_EQ(ss.str(), "1101(D)");
}
