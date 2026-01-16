
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "input.h"
#include "testhelper.h"
#include "wireconnector.h"


using namespace sim;


TEST(wireconnector_tests, construction_default)
{
    // arrange
    sim::system sys;

    // act
    wireconnector wc(sys);

    // assert
    EXPECT_EQ(wc.name(), "unnamed0000");
    EXPECT_EQ(wc.in(), sys.undefined());
    EXPECT_TRUE(wc.q().state().isUndefined());
}

TEST(wireconnector_tests, construction_with_name)
{
    // arrange
    sim::system sys;

    // act
    wireconnector wc(sim::system(), "test");

    // assert
    EXPECT_EQ(wc.name(), "test");
    EXPECT_EQ(wc.in(), sys.undefined());
    EXPECT_TRUE(wc.q().state().isUndefined());
}


TEST(wireconnector_tests, connect)
{
    // arrange
    sim::system sys;
    wireconnector wc(sys);
    wc.connect(sys.low());
    sys.stepTillStable();

    // act
    wc.connect(sys.high());
    sys.stepTillStable();

    auto s = wc.q().state();

    // assert 
    EXPECT_TRUE(s.isLogicHigh());
}

TEST(wireconnector_tests, reconnect)
{
    // arrange
    sim::system sys;
    wireconnector wc(sys);
    wc.connect(sys.high());

    // act
    wc.connect(sys.low());

    sys.stepTillStable();
    auto s = wc.q().state();

    // assert 
    EXPECT_TRUE(s.isLogicLow());
}