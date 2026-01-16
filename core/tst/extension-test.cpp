
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "extensions.h"
#include "testhelper.h"
#include "vector.h"

using namespace sim;

TEST(extension_tests, append_vector_vector)
{
    // arrange
    sim::system sys;
    vector v1({ sys.low(),sys.high() });
    vector v0({ sys.high(),sys.high(),sys.undefined() });

    // act
    auto va = append(v1, v0);

    // assert
    ASSERT_EQ(vectorToString(va), "LHHHx");
}

TEST(extension_tests, append_wire_wire)
{
    // arrange
    sim::system sys;
    wire w0(sys.low());
    wire w1(sys.high());

    // act
    auto va = append(w1, w0);

    // assert
    ASSERT_EQ(vectorToString(va), "HL");
}

TEST(extension_tests, append_vector_to_wire)
{
    // arrange
    sim::system sys;
    wire w0(sys.undefined());
    vector v1({ sys.low(),sys.high() });

    // act
    auto va = append(v1, w0);

    // assert
    ASSERT_EQ(vectorToString(va), "LHx");
}

TEST(extension_tests, append_wire_to_vector)
{
    // arrange
    sim::system sys;
    vector v0({ sys.low(),sys.high() });
    wire w1(sys.undefined());

    // act
    auto va = append(w1, v0);

    // assert
    ASSERT_EQ(vectorToString(va), "xLH");
}

TEST(extension_tests, extend_wire)
{
    // arrange
    sim::system sys;
    wire w(sys.high());

    // act
    auto va = extend(w, 3);

    // assert
    ASSERT_EQ(vectorToString(va), "LLH");
}

TEST(extension_tests, extend_vector)
{
    // arrange
    sim::system sys;
    vector v({ sys.undefined(),sys.high() });

    // act
    auto va = extend(v, 5);

    // assert
    ASSERT_EQ(vectorToString(va), "LLLxH");
}

TEST(extension_tests, extend_vector_extend_smaller)
{
    // arrange
    sim::system sys;
    vector v({ sys.undefined(),sys.high() });

    // act/assert
    EXPECT_THROW(extend(v, 1), std::invalid_argument);
}

TEST(extension_tests, extend_wire_extend_smaller)
{
    // arrange
    sim::system sys;
    wire w = sys.createwire();

    // act/assert
    EXPECT_THROW(extend(w, 0), std::invalid_argument);
}

TEST(extension_tests, signextend_vector_extend_smaller)
{
    // arrange
    sim::system sys;
    vector v({ sys.undefined(),sys.high() });

    // act/assert
    EXPECT_THROW(signextend(v, 1), std::invalid_argument);
}

TEST(extension_tests, signextend_vector)
{
    // arrange
    sim::system sys;
    vector vp({ sys.low(), sys.high()});
    vector vn({ sys.high(), sys.low()});

    // act
    auto vp2 = signextend(vp, 8);
    auto vn2 = signextend(vn, 8);

    // assert
    ASSERT_EQ(vectorToString(vp2), "LLLLLLLH");
    ASSERT_EQ(vectorToString(vn2), "HHHHHHHL");
}

TEST(extension_tests, sub)
{
    // arrange
    sim::system sys;
    vector v({ sys.low(), sys.undefined(), sys.high(), sys.high(), sys.low()});

    // act
    auto v1 = sub(v, 0, 3);
    auto v2 = sub(v, 1, 3);
    auto v3 = sub(v, 2, 3);
    auto v4 = sub(v, 1, 0);

    // assert
    ASSERT_EQ(vectorToString(v1), "HHL");
    ASSERT_EQ(vectorToString(v2), "xHH");
    ASSERT_EQ(vectorToString(v3), "LxH");
    ASSERT_EQ(vectorToString(v4), "");
}

TEST(extension_tests, sub_out_of_range)
{
    // arrange
    sim::system sys;
    vector v({ sys.low(), sys.undefined(), sys.high(), sys.high(), sys.low() });

    // act/assert
    EXPECT_THROW(sub(v,0,6), std::invalid_argument);
    EXPECT_THROW(sub(v,1,5), std::invalid_argument);
    EXPECT_THROW(sub(v,6,1), std::invalid_argument);
}

