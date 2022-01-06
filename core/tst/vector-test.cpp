
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "vector.h"

TEST(vector_tests, construct)
{
    // arrange
    sim::system sys;
    sys.step(1);

    // act
    sim::vector v1(sys, 8);
    sim::vector v2(sys.low(), sys.high());
    sim::vector v3(sys.undefined(), sys.high());
    auto v4 = sim::vector::fromLiteral(sys, 8, 129);

    // assert
    ASSERT_EQ(v1.getsystem(), sys);
    ASSERT_EQ(v1.size(), 8);
    ASSERT_EQ(v1.getvalue(), -1);

    ASSERT_EQ(v2.getsystem(), sys);
    ASSERT_EQ(v2.size(), 2);
    ASSERT_EQ(v2.getvalue(), 1);

    ASSERT_EQ(v3.getsystem(), sys);
    ASSERT_EQ(v3.size(), 2);
    ASSERT_EQ(v3.getvalue(), -1);

    ASSERT_EQ(v4.getsystem(), sys);
    ASSERT_EQ(v4.size(), 8);
    ASSERT_EQ(v4.getvalue(), 129);
}

