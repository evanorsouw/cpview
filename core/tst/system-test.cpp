
#include <memory>
#include "gtest/gtest.h"
#include "system.h"

using namespace sim;


TEST(system_tests, default_wires)
{
    // arrange
    auto sys = std::make_shared<sim::system>();
    sys->step(1);

    // act
    auto low = sys->low();
    auto high = sys->high();
    auto undef = sys->undefined();

    // assert
    EXPECT_EQ(low.id(), 0);
    EXPECT_EQ(high.id(), 1);
    EXPECT_EQ(undef.id(), 2);
    EXPECT_EQ(sys->getwirestate(low), wirestate::low());
    EXPECT_EQ(sys->getwirestate(high), wirestate::high());
    EXPECT_EQ(sys->getwirestate(undef), wirestate::undefined());
}

TEST(system_tests, createwire)
{
    // arrange
    auto sys = std::make_shared<sim::system>();

    // act
    auto w1 = sys->createwire();
    auto w2 = sys->createwire();

    // assert
    EXPECT_NE(w1.id(), w2.id());
    EXPECT_EQ(sys->getwirestate(w1), wirestate::undefined());
    EXPECT_EQ(sys->getwirestate(w2), wirestate::undefined());
}

TEST(system_tests, setwirestate)
{
    // arrange
    auto sys = std::make_shared<sim::system>();
    auto w1 = sys->createwire();

    sys->setwirestate(w1, wirestate::low(), 0);
    sys->step(1);

    // act
    sys->setwirestate(w1, wirestate::high(), 3);

    std::vector<wirestate> states;
    for (int i = 0; i < 5; ++i)
    {
        sys->step(1);
        auto s = sys->getwirestate(w1);
        states.push_back(s);
    }

    // assert
}


