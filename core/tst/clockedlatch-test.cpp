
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
    sim::vector vec(sys, { sys.low(), sys.low(), sys.high() });

    // act
    sim::clockedlatch lat1(sys, 2);
    sim::clockedlatch lat2(sys, "a1", 3);
    sim::clockedlatch lat3(sys, 4, clk);
    sim::clockedlatch lat4(sys, "a2", 5, clk);
    sim::clockedlatch lat5(sys, vec);
    sim::clockedlatch lat6(sys, "a3", vec);
    sim::clockedlatch lat7(sys, vec, clk);
    sim::clockedlatch lat8(sys, "a4", vec, clk);
    sys.step(2);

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
    ASSERT_EQ(lat3.getclock().id(), clk.out().id());
    ASSERT_EQ(lat3.getin()[0].id(), sys.undefined().id());

    ASSERT_EQ(lat4.name(), "a2");
    ASSERT_EQ(lat4.getnoutputs(), 5);
    ASSERT_EQ(lat4.getninputs(), 6);
    ASSERT_EQ(lat4.getclock().id(), clk.out().id());
    ASSERT_EQ(lat4.getin()[0].id(), sys.undefined().id());

    ASSERT_THAT(lat5.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat5.getnoutputs(), 3);
    ASSERT_EQ(lat5.getninputs(), 4);
    ASSERT_EQ(lat5.getclock().id(), sys.undefined().id());
    ASSERT_EQ(lat5.getin()[0].id(), sys.low().id());
    ASSERT_EQ(lat5.getin()[1].id(), sys.low().id());
    ASSERT_EQ(lat5.getin()[2].id(), sys.high().id());

    ASSERT_EQ(lat6.name(), "a3");
    ASSERT_EQ(lat6.getnoutputs(), 3);
    ASSERT_EQ(lat6.getninputs(), 4);
    ASSERT_EQ(lat6.getclock().id(), sys.undefined().id());
    ASSERT_EQ(lat6.getin()[0].id(), sys.low().id());

    ASSERT_THAT(lat7.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat7.getnoutputs(), 3);
    ASSERT_EQ(lat7.getninputs(), 4);
    ASSERT_EQ(lat7.getclock().id(), clk.out().id());
    ASSERT_EQ(lat7.getin()[0].id(), sys.low().id());

    ASSERT_EQ(lat8.name(), "a4");
    ASSERT_EQ(lat8.getnoutputs(), 3);
    ASSERT_EQ(lat8.getninputs(), 4);
    ASSERT_EQ(lat8.getclock().id(), clk.out().id());
    ASSERT_EQ(lat8.getin()[0].id(), sys.low().id());
}

TEST(clockedlatch, clock)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::clock clk(sys, 3);
    sim::vector vec(sys, 4);
    sim::clockedlatch lat(sys, vec, clk);

    // act
    std::vector<uint64_t> states;
    for (int i = 0; i < 16; ++i)
    {
        vec.setvalue(i);
        lat.setin(vec);
        sys.step(1);
        states.push_back(lat.q().getvalue());
    }

    // assert
    ASSERT_THAT(states, testing::ElementsAreArray({0,0,0,2,2,2,5,5,5,8,8,8,11,11,11,14}));
}

TEST(clockedlatch, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::clockedlatch latch(sys, sim::vector(sys, 4).setvalue(13), sim::clock(sys, 2));

    sys.step(5);

    // act
    ss << latch;

    // assert
    ASSERT_EQ(ss.str(), "1101(13)");
}
