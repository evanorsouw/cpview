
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

static void verifyVectorAnd(uint64_t v1, uint64_t v2, uint64_t expectedvalue)
{
    sim::system sys;
    auto vec1 = sim::vector::fromLiteral(sys, 6, v1);
    auto vec2 = sim::vector::fromLiteral(sys, 6, v2);

    // act
    auto vec3 = vec1 & vec2;
    sys.step(2);

    // assert
    ASSERT_EQ(vec3.getvalue(), expectedvalue);
}

TEST(vector_tests, anding)
{
    verifyVectorAnd(0b000, 0b111, 0b000);
    verifyVectorAnd(0b111, 0b111, 0b111);
    verifyVectorAnd(0b000, 0b111, 0b000);
    verifyVectorAnd(0b110, 0b011, 0b010);
}

static void verifyVectorOr(uint64_t v1, uint64_t v2, uint64_t expectedvalue)
{
    sim::system sys;
    auto vec1 = sim::vector::fromLiteral(sys, 6, v1);
    auto vec2 = sim::vector::fromLiteral(sys, 6, v2);

    // act
    auto vec3 = vec1 | vec2;
    sys.step(2);

    // assert
    ASSERT_EQ(vec3.getvalue(), expectedvalue);
}

TEST(vector_tests, oring)
{
    verifyVectorOr(0b000, 0b111, 0b111);
    verifyVectorOr(0b111, 0b111, 0b111);
    verifyVectorOr(0b000, 0b111, 0b111);
    verifyVectorOr(0b110, 0b011, 0b111);
    verifyVectorOr(0b100, 0b001, 0b101);
}

static void verifyVectorXor(uint64_t v1, uint64_t v2, uint64_t expectedvalue)
{
    sim::system sys;
    auto vec1 = sim::vector::fromLiteral(sys, 6, v1);
    auto vec2 = sim::vector::fromLiteral(sys, 6, v2);

    // act
    auto vec3 = vec1 ^ vec2;
    sys.step(2);

    // assert
    ASSERT_EQ(vec3.getvalue(), expectedvalue);
}

TEST(vector_tests, xoring)
{
    verifyVectorXor(0b000, 0b111, 0b111);
    verifyVectorXor(0b111, 0b111, 0b000);
    verifyVectorXor(0b000, 0b111, 0b111);
    verifyVectorXor(0b110, 0b011, 0b101);
    verifyVectorXor(0b100, 0b001, 0b101);
}

static void verifyVectorNot(uint64_t vin, uint64_t expectedvalue)
{
    sim::system sys;
    auto vec = sim::vector::fromLiteral(sys, 6, vin);
    
    // act
    auto vnot = !vec;
    sys.step(2);

    // assert
    ASSERT_EQ(vnot.getvalue(), expectedvalue);
}

TEST(vector_tests, invert)
{
    verifyVectorNot(0b111, 0b111000);
    verifyVectorNot(0b000, 0b111111);
    verifyVectorNot(0b110, 0b111001);
    verifyVectorNot(0b100, 0b111011);
}

