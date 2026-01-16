
#include "gtest/gtest.h"
#include "input.h"
#include "logic_operators.h"
#include "system.h"
#include "wire.h"

using namespace sim;

TEST(wire_tests, construct_via_system)
{
    // arrange
    sim::system sys;

    //act
    sim::wire wu = sys.createwire();
    sim::wire w0 = sys.createwire(wirestate::low());
    sim::wire w1 = sys.createwire(wirestate::high());

    // assert
    ASSERT_EQ(wu.state(), wirestate::undefined());

    ASSERT_EQ(w0.state(), wirestate::low());
    ASSERT_EQ(w1.state(), wirestate::high().transitionSet());
}

TEST(wire_tests, operator_and)
{
    // arrange
    sim::system sys;
    sim::wire wu = sys.createwire();
    sim::wire w0 = sys.createwire(wirestate::low());
    sim::wire w1 = sys.createwire(wirestate::high());

    // act
    auto g1 = wu & w1;
    auto g2 = w1 & wu;
    auto g3 = w0 & wu;
    auto g4 = wu & w0;
    auto g5 = w0 & w0;
    auto g6 = w0 & w1;
    auto g7 = w1 & w0;
    auto g8 = w1 & w1;
    sys.step(2);

    // assert
    ASSERT_EQ(g1.state(), wirestate::undefined());
    ASSERT_EQ(g2.state(), wirestate::undefined());
    ASSERT_EQ(g3.state(), wirestate::low());
    ASSERT_EQ(g4.state(), wirestate::low());
    ASSERT_EQ(g5.state(), wirestate::low());
    ASSERT_EQ(g6.state(), wirestate::low());
    ASSERT_EQ(g7.state(), wirestate::low());
    ASSERT_EQ(g8.state(), wirestate::high());
}

TEST(wire_tests, operator_or)
{
    // arrange
    sim::system sys;
    sim::wire wu = sys.createwire();
    sim::wire w0 = sys.createwire(wirestate::low());
    sim::wire w1 = sys.createwire(wirestate::high());

    // act
    auto g1 = wu | w1;
    auto g2 = w1 | wu;
    auto g3 = wu | w0;
    auto g4 = w0 | wu;
    auto g5 = w0 | w0;
    auto g6 = w0 | w1;
    auto g7 = w1 | w0;
    auto g8 = w1 | w1;
    sys.step(2);

    // assert
    ASSERT_EQ(g1.state(), wirestate::high());
    ASSERT_EQ(g2.state(), wirestate::high());
    ASSERT_EQ(g3.state(), wirestate::undefined());
    ASSERT_EQ(g4.state(), wirestate::undefined());
    ASSERT_EQ(g5.state(), wirestate::low());
    ASSERT_EQ(g6.state(), wirestate::high());
    ASSERT_EQ(g7.state(), wirestate::high());
    ASSERT_EQ(g8.state(), wirestate::high());
}

TEST(wire_tests, operator_xor)
{
    // arrange
    sim::system sys;
    sim::wire wu = sys.createwire();
    sim::wire w0 = sys.createwire(wirestate::low());
    sim::wire w1 = sys.createwire(wirestate::high());

    // act
    auto g1 = wu ^ w1;
    auto g2 = w0 ^ wu;
    auto g3 = w0 ^ w0;
    auto g4 = w0 ^ w1;
    auto g5 = w1 ^ w0;
    auto g6 = w1 ^ w1;
    sys.step(2);

    // assert
    ASSERT_EQ(g1.state(), wirestate::undefined());
    ASSERT_EQ(g2.state(), wirestate::undefined());
    ASSERT_EQ(g3.state(), wirestate::low());
    ASSERT_EQ(g4.state(), wirestate::high());
    ASSERT_EQ(g5.state(), wirestate::high());
    ASSERT_EQ(g6.state(), wirestate::low());
}

TEST(wire_tests, operator_not)
{
    // arrange
    sim::system sys;
    sim::wire wu = sys.createwire();
    sim::wire w0 = sys.createwire(wirestate::low());
    sim::wire w1 = sys.createwire(wirestate::high());

    // act
    auto g1 = !wu;
    auto g2 = !w0;
    auto g3 = !w1;
    sys.step(2);

    // assert
    ASSERT_EQ(g1.state(), wirestate::undefined());
    ASSERT_EQ(g2.state(), wirestate::high());
    ASSERT_EQ(g3.state(), wirestate::low());
}
