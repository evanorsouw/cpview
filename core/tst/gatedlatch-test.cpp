
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "input.h"
#include "gatedlatch.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"

using namespace sim;

TEST(gatedlatch_tests, construct)
{
    // arrange
    sim::system sys;
    sim::input enable(sys, wirestate::low());
    sim::vector vec(sys, { sys.low(), sys.low(), sys.high() });

    // act
    sim::gatedlatch lat1(sys, 2);
    sim::gatedlatch lat2(sys, "a1", 3);
    sim::gatedlatch lat3(sys, 4, enable);
    sim::gatedlatch lat4(sys, "a2", 5, enable);
    sim::gatedlatch lat5(sys, vec);
    sim::gatedlatch lat6(sys, "a3", vec);
    sim::gatedlatch lat7(sys, vec, enable);
    sim::gatedlatch lat8(sys, "a4", vec, enable);
    sys.step(2);

    // assert
    ASSERT_THAT(lat1.name(), testing::StartsWith("unnamed"));
    ASSERT_EQ(lat1.getnoutputs(), 2);
    ASSERT_EQ(lat1.getninputs(), 3);
    ASSERT_EQ(lat1.getenable().id(), sys.undefined().id());

    ASSERT_EQ(lat2.name(), "a1");
    ASSERT_EQ(lat2.getnoutputs(), 3);
    ASSERT_EQ(lat2.getninputs(), 4);
    ASSERT_EQ(lat2.getenable().id(), sys.undefined().id());
    ASSERT_EQ(lat2.getin()[0].id(), sys.undefined().id());

    ASSERT_THAT(lat3.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat3.getnoutputs(), 4);
    ASSERT_EQ(lat3.getninputs(), 5);
    ASSERT_EQ(lat3.getenable().id(), enable.out().id());
    ASSERT_EQ(lat3.getin()[0].id(), sys.undefined().id());

    ASSERT_EQ(lat4.name(), "a2");
    ASSERT_EQ(lat4.getnoutputs(), 5);
    ASSERT_EQ(lat4.getninputs(), 6);
    ASSERT_EQ(lat4.getenable().id(), enable.out().id());
    ASSERT_EQ(lat4.getin()[0].id(), sys.undefined().id());

    ASSERT_THAT(lat5.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat5.getnoutputs(), 3);
    ASSERT_EQ(lat5.getninputs(), 4);
    ASSERT_EQ(lat5.getenable().id(), sys.undefined().id());
    ASSERT_EQ(lat5.getin()[0].id(), sys.low().id());
    ASSERT_EQ(lat5.getin()[1].id(), sys.low().id());
    ASSERT_EQ(lat5.getin()[2].id(), sys.high().id());

    ASSERT_EQ(lat6.name(), "a3");
    ASSERT_EQ(lat6.getnoutputs(), 3);
    ASSERT_EQ(lat6.getninputs(), 4);
    ASSERT_EQ(lat6.getenable().id(), sys.undefined().id());
    ASSERT_EQ(lat6.getin()[0].id(), sys.low().id());

    ASSERT_THAT(lat7.name(), testing::StartsWith("unname"));
    ASSERT_EQ(lat7.getnoutputs(), 3);
    ASSERT_EQ(lat7.getninputs(), 4);
    ASSERT_EQ(lat7.getenable().id(), enable.out().id());
    ASSERT_EQ(lat7.getin()[0].id(), sys.low().id());

    ASSERT_EQ(lat8.name(), "a4");
    ASSERT_EQ(lat8.getnoutputs(), 3);
    ASSERT_EQ(lat8.getninputs(), 4);
    ASSERT_EQ(lat8.getenable().id(), enable.out().id());
    ASSERT_EQ(lat8.getin()[0].id(), sys.low().id());
}

TEST(gatedlatch_tests, enable)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::input i1(sys, wirestate::low());
    sim::input enable2(sys, wirestate::high());
    sim::gatedlatch lat1(sys, sim::vector(sys,i1), sys.high());
    sim::gatedlatch lat2(sys, sim::vector(sys,i1), enable2);

    // act
    sys.step(1);
    enable2 = wirestate::low();
    i1 = wirestate::high();
    sys.step(3);

    // assert
    ASSERT_EQ(lat1.q()[0].state(), wirestate::high());
    ASSERT_EQ(lat2.q()[0].state(), wirestate::low());
}

TEST(gatedlatch_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::input enable(sys, wirestate::high());
    sim::input i1(sys, wirestate::low());
    sim::input i2(sys, wirestate::high());
    sim::vector vec(sys, {i1, i2});
    sim::gatedlatch latch(sys, vec, enable);

    // act
    ss << latch;
    sys.step(1);
    ss << latch;

    i1 = wirestate::high();

    sys.step(1);
    ss << latch;

    sys.step(1);
    ss << latch;

    // assert
    ASSERT_EQ(ss.str(), "??(0)??(0)10(2)11(3)");
}
