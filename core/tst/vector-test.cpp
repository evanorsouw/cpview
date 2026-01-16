
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "extensions.h"
#include "logic_operators.h"
#include "testhelper.h"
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
    ASSERT_EQ(v1.system(), sys);
    ASSERT_EQ(v1.size(), 8);
    ASSERT_EQ(v1.getvalue<sim::uint128_t>(), std::optional<sim::uint128_t>());

    ASSERT_EQ(v2.system(), sys);
    ASSERT_EQ(v2.size(), 2);
    ASSERT_EQ(v2.getvalue<sim::uint128_t>(), std::optional<sim::uint128_t>(1));

    ASSERT_EQ(v3.system(), sys);
    ASSERT_EQ(v3.size(), 2);
    ASSERT_EQ(v3.getvalue<sim::uint128_t>(), std::optional<sim::uint128_t>());

    ASSERT_EQ(v4.system(), sys);
    ASSERT_EQ(v4.size(), 8);
    ASSERT_EQ(v4.getvalue<sim::uint128_t>(), std::optional<sim::uint128_t>(129));
}

static void verifyVectorAnd(uint64_t v1, uint64_t v2, uint64_t expectedvalue)
{
    sim::system sys;
    auto vec1 = sim::vector::fromLiteral(sys, 6, v1);
    auto vec2 = sim::vector::fromLiteral(sys, 6, v2);

    // act
    auto vec3 = vec1 & vec2;
    auto n = sys.stepTillStable();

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

TEST(vector_tests, append_wire)
{
    // arrange
    sim::system sys;
    auto v1 = sim::vector::fromLiteral(sys, 2, 3);
    sys.step(1);

    // act
    auto v2 = v1.append(sys.low());
    auto v3 = v1.append(sys.high());

    // assert
    ASSERT_EQ(vectorToString(v2), "LHH");
    ASSERT_EQ(vectorToString(v3), "HHH");
}

TEST(vector_tests, append_vector)
{
    // arrange
    sim::system sys;
    auto v =  sim::vector::fromLiteral(sys, 2, 3);
    auto va = sim::vector::fromLiteral(sys, 3, 2);
    auto vb = sim::vector::fromLiteral(sys, 3, 5);
    sys.step(1);

    // act
    auto v1 = v.append(va);
    auto v2 = v.append(vb);

    // assert
    ASSERT_EQ(vectorToString(v1), "LHLHH");
    ASSERT_EQ(vectorToString(v2), "HLHHH");
}

TEST(vector_tests, prepend_wire)
{
    // arrange
    sim::system sys;
    auto v1 = sim::vector::fromLiteral(sys, 2, 3);
    sys.step(1);

    // act
    auto v2 = v1.prepend(sys.low());
    auto v3 = v1.prepend(sys.high());

    // assert
    ASSERT_EQ(vectorToString(v2), "HHL");
    ASSERT_EQ(vectorToString(v3), "HHH");
}

TEST(vector_tests, prepend_vector)
{
    // arrange
    sim::system sys;
    auto v =  sim::vector::fromLiteral(sys, 2, 0b11);
    auto va = sim::vector::fromLiteral(sys, 3, 0b010);
    auto vb = sim::vector::fromLiteral(sys, 3, 0b101);
    sys.step(1);

    // act
    auto v1 = v.prepend(va);
    auto v2 = v.prepend(vb);

    // assert
    ASSERT_EQ(vectorToString(v1), "HHLHL");
    ASSERT_EQ(vectorToString(v2), "HHHLH");
}

TEST(vector_tests, extend)
{
    // arrange
    sim::system sys;
    sys.step(1);

    // act
    auto v = sim::vector::fromLiteral(sys, 4, 1).extend(8);

    // assert
    ASSERT_EQ(vectorToString(v), "LLLLLLLH");
}

TEST(vector_tests, signextend)
{
    // arrange
    sim::system sys;
    sys.step(1);

    // act
    auto v1 = sim::vector::fromLiteral(sys, 4, 1).signextend(8);
    auto v2 = sim::vector::fromLiteral(sys, 4, 9).signextend(8);
    auto v3 = sim::vector::fromLiteral(sys, 5, 9).signextend(8);
    auto v4 = sim::vector::fromLiteral(sys, 1, 0).signextend(8);
    auto v5 = sim::vector::fromLiteral(sys, 1, 1).signextend(8);

    // assert
    ASSERT_EQ(vectorToString(v1), "LLLLLLLH");
    ASSERT_EQ(vectorToString(v2), "HHHHHLLH");
    ASSERT_EQ(vectorToString(v3), "LLLLHLLH");
    ASSERT_EQ(vectorToString(v4), "LLLLLLLL");
    ASSERT_EQ(vectorToString(v5), "HHHHHHHH");
}

TEST(vector_tests, sub)
{
    // arrange
    sim::system sys;
    sys.step(1);

    // act
    auto v = sim::vector::fromLiteral(sys, 6, 0b001011).sub(1,3);

    // assert
    ASSERT_EQ(vectorToString(v), "HLH");
}
