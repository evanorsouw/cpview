
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "digitalsim.h"

TEST(adder_test, construct)
{
    // arrange
    sim::system sys;
    auto v1 = sim::vector::fromLiteral(sys, 6, 19);
    auto v2 = sim::vector::fromLiteral(sys, 6, 62);
    sim::input c1(sys, sim::wirestate::low());
    sim::input c2(sys, sim::wirestate::high());

    // act
    sim::adder a1(v1, v2);
    sim::adder a2("aap1", v2, v1);
    sim::adder a3(v1, v2, c1);
    sim::adder a4("aap2", v1, v1, c2);

    auto at = sys.stepTillStable();

    // assert
    ASSERT_THAT(a1.name(), testing::StartsWith("unnamed"));
    ASSERT_EQ(a1.geta().getvalue(), 19);
    ASSERT_EQ(a1.getb().getvalue(), 62);
    ASSERT_EQ(a1.getcin().state().logicstate(), 0);
    ASSERT_EQ(a1.getninputs(), 13);
    ASSERT_EQ(a1.getnoutputs(), 8);

    ASSERT_EQ(a2.name(), "aap1");
    ASSERT_EQ(a2.geta().getvalue(), 62);
    ASSERT_EQ(a2.getb().getvalue(), 19);
    ASSERT_EQ(a2.getcin().state().logicstate(), 0);
    ASSERT_EQ(a2.getninputs(), 13);
    ASSERT_EQ(a2.getnoutputs(), 8);

    ASSERT_THAT(a3.name(), testing::StartsWith("unnamed"));
    ASSERT_EQ(a3.geta().getvalue(), 19);
    ASSERT_EQ(a3.getb().getvalue(), 62);
    ASSERT_EQ(a3.getcin().state().logicstate(), 0);
    ASSERT_EQ(a3.getninputs(), 13);
    ASSERT_EQ(a3.getnoutputs(), 8);

    ASSERT_EQ(a4.name(), "aap2");
    ASSERT_EQ(a4.geta().getvalue(), 19);
    ASSERT_EQ(a4.getb().getvalue(), 19);
    ASSERT_EQ(a4.getcin().state().logicstate(), 1);
    ASSERT_EQ(a4.getninputs(), 13);
    ASSERT_EQ(a4.getnoutputs(), 8);
}

static void verifyProcessOk(int valuea, int valueb, int cin, int expectedout, int expectedcout, int expectedoverflow)
{
    // arrange
    sim::system sys;
    int n = 6;  // 6-bit adder [0,63] or [-32,31]
    auto v1 = sim::vector::fromLiteral(sys, n, valuea);
    auto v2 = sim::vector::fromLiteral(sys, n, valueb);
    sim::input c(sys, sim::wirestate::logicstate(cin));
    
    auto add = sim::adder(v1, v2, c);

    // act
    sys.stepTillStable();
    
    // assert
    ASSERT_EQ(add.q().getvalue(), expectedout);
    ASSERT_EQ(add.cout().state().logicstate(), expectedcout);
    ASSERT_EQ(add.overflow().state().logicstate(), expectedoverflow);
}

TEST(adder_test, process_unsigned)
{
    verifyProcessOk(0, 0, 0, 0, 0, 0);
    verifyProcessOk(1, 0, 0, 1, 0, 0);
    verifyProcessOk(0, 1, 0, 1, 0, 0);
    verifyProcessOk(0, 0, 1, 1, 0, 0);
    verifyProcessOk(62, 1, 0, 63, 0, 0);
    verifyProcessOk(1, 62, 0, 63, 0, 0);
    verifyProcessOk(1, 62, 1, 0, 1, 0);
    verifyProcessOk(10, 62, 0, 8, 1, 0);
    verifyProcessOk(10, 62, 1, 9, 1, 0);
}

TEST(adder_test, process_signed)
{
    verifyProcessOk(-30, 20, 0, 54, 0, 0);
    verifyProcessOk(-10, -12, 0, 42, 1, 0);
    verifyProcessOk(-30, -20, 0, 14, 1, 1);
    verifyProcessOk(10, 12, 0, 22, 0, 0);
    verifyProcessOk(30, 20, 0, 50, 0, 1);
    verifyProcessOk(30, -20, 0, 10, 1, 0);
}

static void verifyProcessUndefined(
    int bita0, int bitb0, int cin, 
    std::optional<sim::uint128_t> expectedout, int expectedcout)
{
    // arrange
    sim::system sys;
    auto v1 = sim::vector::fromLiteral(sys, 6, 0);
    v1[0] = sys.createwire(sim::wirestate::logicstate(bita0));
    auto v2 = sim::vector::fromLiteral(sys, 6, 0);
    v2[0] = sys.createwire(sim::wirestate::logicstate(bitb0));
    sim::input c(sys, sim::wirestate::logicstate(cin));

    auto add = sim::adder(v1, v2, c);

    // act
    sys.stepTillStable();

    // assert
    ASSERT_EQ(add.q().getvalue(), expectedout);
    ASSERT_EQ(add.cout().state().logicstate(), expectedcout);
}

TEST(adder_test, process_undefined)
{
    std::optional<sim::uint128_t> undef;
    verifyProcessUndefined(-1, 0, 0, undef, -1);
    verifyProcessUndefined(0, -1, 0, undef, -1);
    verifyProcessUndefined(0, 0, -1, undef, -1);
}
