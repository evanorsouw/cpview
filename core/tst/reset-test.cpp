
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "reset.h"

using namespace sim;

TEST(reset_tests, construct)
{
    // arrange
    sim::system sys;

    //act
    sim::reset r1(sys, 10);
    sim::reset r2(sys, "res", 20);
    sys.step(1);

    // assert
    ASSERT_EQ(r1.out().state(), wirestate::low());
    ASSERT_EQ(r1.getlatency(), 10);
    ASSERT_THAT(r1.name(), testing::StartsWith("unnamed"));

    ASSERT_EQ(r2.out().state(), wirestate::low());
    ASSERT_EQ(r2.getlatency(), 20);
    ASSERT_EQ(r2.name(), "res" );
}

TEST(reset_tests, changeOutputAfterLatency)
{
    // arrange
    sim::system sys;
    sim::reset res(sys, 10);
    sys.step(1);

    //act
    auto s1 = res.out().state();
    sys.step(8);
    auto s2 = res.out().state();
    sys.step(2);
    auto s3 = res.out().state();
    sys.step(999);
    auto s4 = res.out().state();

    // assert
    ASSERT_EQ(s1, wirestate::low());
    ASSERT_EQ(s2, wirestate::low());
    ASSERT_EQ(s3, wirestate::high().transitionSet());
    ASSERT_EQ(s4, wirestate::high());
}
