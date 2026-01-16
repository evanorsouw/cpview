
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "uint128.h"
#include <sstream>

using namespace sim;

TEST(uint128_tests, construction)
{
    uint128_t a;
    EXPECT_EQ(a, uint128_t(0));

    uint128_t b(42);
    EXPECT_EQ(static_cast<uint64_t>(b), 42);

    uint128_t c(0x123456789ABCDEF0ULL, 0xFEDCBA9876543210ULL);
    EXPECT_EQ(static_cast<uint64_t>(c), 0xFEDCBA9876543210ULL);
}

TEST(uint128_tests, construction_signed)
{
    uint128_t positive(5);
    EXPECT_EQ(static_cast<uint64_t>(positive), 5);

    uint128_t negative(-1);
    EXPECT_EQ(negative, uint128_t(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL));
}

TEST(uint128_tests, bitwise_and)
{
    uint128_t a(0xFF00FF00FF00FF00ULL, 0x00FF00FF00FF00FFULL);
    uint128_t b(0xF0F0F0F0F0F0F0F0ULL, 0x0F0F0F0F0F0F0F0FULL);
    uint128_t result = a & b;
    EXPECT_EQ(result, uint128_t(0xF000F000F000F000ULL, 0x000F000F000F000FULL));
}

TEST(uint128_tests, bitwise_or)
{
    uint128_t a(0xFF00FF00FF00FF00ULL, 0x00FF00FF00FF00FFULL);
    uint128_t b(0x0F0F0F0F0F0F0F0FULL, 0xF0F0F0F0F0F0F0F0ULL);
    uint128_t result = a | b;
    EXPECT_EQ(result, uint128_t(0xFF0FFF0FFF0FFF0FULL, 0xF0FFF0FFF0FFF0FFULL));
}

TEST(uint128_tests, bitwise_xor)
{
    uint128_t a(0xAAAAAAAAAAAAAAAAULL, 0x5555555555555555ULL);
    uint128_t b(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    uint128_t result = a ^ b;
    EXPECT_EQ(result, uint128_t(0x5555555555555555ULL, 0xAAAAAAAAAAAAAAAAULL));
}

TEST(uint128_tests, bitwise_not)
{
    uint128_t a(0xAAAAAAAAAAAAAAAAULL, 0x5555555555555555ULL);
    uint128_t result = ~a;
    EXPECT_EQ(result, uint128_t(0x5555555555555555ULL, 0xAAAAAAAAAAAAAAAAULL));
}

TEST(uint128_tests, shift_left_small)
{
    uint128_t a(0, 1);
    EXPECT_EQ(a << 4, uint128_t(0, 16));
    EXPECT_EQ(a << 8, uint128_t(0, 256));
}

TEST(uint128_tests, shift_left_across_boundary)
{
    uint128_t a(0, 0x8000000000000000ULL);
    EXPECT_EQ(a << 1, uint128_t(1, 0));
    EXPECT_EQ(a << 4, uint128_t(8, 0));
}

TEST(uint128_tests, shift_left_large)
{
    uint128_t a(0, 0xFF);
    EXPECT_EQ(a << 64, uint128_t(0xFF, 0));
    EXPECT_EQ(a << 68, uint128_t(0xFF0, 0));
}

TEST(uint128_tests, shift_right_small)
{
    uint128_t a(0, 256);
    EXPECT_EQ(a >> 4, uint128_t(0, 16));
    EXPECT_EQ(a >> 8, uint128_t(0, 1));
}

TEST(uint128_tests, shift_right_across_boundary)
{
    uint128_t a(1, 0);
    EXPECT_EQ(a >> 1, uint128_t(0, 0x8000000000000000ULL));
    EXPECT_EQ(a >> 4, uint128_t(0, 0x1000000000000000ULL));
}

TEST(uint128_tests, shift_right_large)
{
    uint128_t a(0xFF00000000000000ULL, 0);
    EXPECT_EQ(a >> 64, uint128_t(0, 0xFF00000000000000ULL));
    EXPECT_EQ(a >> 68, uint128_t(0, 0x0FF0000000000000ULL));
}

TEST(uint128_tests, comparison_equal)
{
    EXPECT_TRUE(uint128_t(1, 2) == uint128_t(1, 2));
    EXPECT_FALSE(uint128_t(1, 2) == uint128_t(1, 3));
    EXPECT_FALSE(uint128_t(1, 2) == uint128_t(2, 2));
}

TEST(uint128_tests, comparison_not_equal)
{
    EXPECT_TRUE(uint128_t(1, 2) != uint128_t(1, 3));
    EXPECT_FALSE(uint128_t(1, 2) != uint128_t(1, 2));
}

TEST(uint128_tests, comparison_less_than)
{
    EXPECT_TRUE(uint128_t(0, 1) < uint128_t(0, 2));
    EXPECT_TRUE(uint128_t(0, 1) < uint128_t(1, 0));
    EXPECT_FALSE(uint128_t(1, 0) < uint128_t(0, 2));
    EXPECT_FALSE(uint128_t(1, 1) < uint128_t(1, 1));
}

TEST(uint128_tests, comparison_greater_than)
{
    EXPECT_TRUE(uint128_t(0, 2) > uint128_t(0, 1));
    EXPECT_TRUE(uint128_t(1, 0) > uint128_t(0, 2));
    EXPECT_FALSE(uint128_t(0, 2) > uint128_t(1, 0));
    EXPECT_FALSE(uint128_t(1, 1) > uint128_t(1, 1));
}

TEST(uint128_tests, bool_conversion)
{
    EXPECT_FALSE(static_cast<bool>(uint128_t(0, 0)));
    EXPECT_TRUE(static_cast<bool>(uint128_t(0, 1)));
    EXPECT_TRUE(static_cast<bool>(uint128_t(1, 0)));
}

TEST(uint128_tests, int_conversion)
{
    uint128_t a(0x123456789ABCDEF0ULL, 0xFEDCBA9876543210ULL);
    EXPECT_EQ(static_cast<uint64_t>(a), 0xFEDCBA9876543210ULL);
    EXPECT_EQ(static_cast<uint32_t>(a), 0x76543210U);
    EXPECT_EQ(static_cast<uint8_t>(a), 0x10U);
}

TEST(uint128_tests, print_decimal_zero)
{
    std::ostringstream ss;
    ss << uint128_t(0);
    EXPECT_EQ(ss.str(), "0");
}

TEST(uint128_tests, print_decimal_small)
{
    std::ostringstream ss;
    ss << uint128_t(12345);
    EXPECT_EQ(ss.str(), "12345");
}

TEST(uint128_tests, print_decimal_small_negative)
{
    std::ostringstream ss;
    ss << uint128_t(-12345);
    // since uint128_t is not signed, initializing a negative will yield a huge positive
    EXPECT_EQ(ss.str(), "340282366920938463463374607431768199111");
}

TEST(uint128_tests, print_decimal_large)
{
    std::ostringstream ss;
    ss << uint128_t(0xFF, 0xFFFFFFFFFFFFFFFFULL);
    EXPECT_EQ(ss.str(), "4722366482869645213695");
}

TEST(uint128_tests, print_hex)
{
    std::ostringstream ss;
    ss << std::hex << uint128_t(0x1234, 0x5678);
    EXPECT_EQ(ss.str(), "12340000000000005678");
}

TEST(uint128_tests, print_hex_uppercase)
{
    std::ostringstream ss;
    ss << std::hex << std::uppercase << uint128_t(0xABCD, 0xEF01);
    EXPECT_EQ(ss.str(), "ABCD000000000000EF01");
}

TEST(uint128_tests, print_with_width)
{
    std::ostringstream ss;
    ss << std::setw(10) << std::setfill('0') << uint128_t(42);
    EXPECT_EQ(ss.str(), "0000000042");
}

TEST(uint128_tests, compound_assignment)
{
    uint128_t a(0xFF, 0xFF);
    a &= uint128_t(0xF0, 0xF0);
    EXPECT_EQ(a, uint128_t(0xF0, 0xF0));

    a |= uint128_t(0x0F, 0x0F);
    EXPECT_EQ(a, uint128_t(0xFF, 0xFF));

    a ^= uint128_t(0xFF, 0xFF);
    EXPECT_EQ(a, uint128_t(0, 0));
}
