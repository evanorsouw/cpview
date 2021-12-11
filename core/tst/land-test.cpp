
#include <memory>
#include "gtest/gtest.h"
#include "input.h"
#include "land.h"
#include "system.h"

using namespace sim;

TEST(land_tests, construct_count)
{
    // arrange
    auto sys = std::make_shared<sim::system>();

    // act
    sim::land gate1(sys, 2);
    sim::land gate2(sys, "aap", 2);

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys->undefined().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys->undefined().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

TEST(land_tests, construct_wires)
{
    // arrange
    auto sys = std::make_shared<sim::system>();

    auto i1 = sys->low();
    auto i2 = sys->high();

    // act
    sim::land gate1(sys, i1, i2);
    sim::land gate2(sys, "aap", i1, i2);

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys->low().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys->high().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

TEST(land_tests, construct_initializer_list)
{
    // arrange
    auto sys = std::make_shared<sim::system>();

    auto i1 = sys->low();
    auto i2 = sys->high();

    // act
    sim::land gate1(sys, { i1, i2 });
    sim::land gate2(sys, "aap", { i1, i2 });

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys->low().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys->high().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

TEST(land_tests, construct_vector)
{
    // arrange
    auto sys = std::make_shared<sim::system>();

    auto i1 = sys->low();
    auto i2 = sys->high();
    auto vec = sim::vector(sys, i1, i2);

    // act
    sim::land gate1(sys, vec);
    sim::land gate2(sys, "aap", vec);

    // assert
    ASSERT_EQ(gate1.name(), "unnamed0000");
    ASSERT_EQ(gate1.getninputs(), 2u);
    EXPECT_EQ(gate1.getinput(0).id(), sys->low().id());
    EXPECT_EQ(gate1.getinput(1).id(), sys->high().id());
    ASSERT_EQ(gate1.getnoutputs(), 1u);
    EXPECT_EQ(gate1.out().id(), gate1.getoutput(0).id());
    ASSERT_EQ(gate2.name(), "aap");
}

static void verifyFunction(wirestate s1, wirestate s2, wirestate s3, wirestate expectedState)
{
    // arrange
    auto sys = std::make_shared<sim::system>();
    sim::input i1(sys, s1);
    sim::input i2(sys, s2);
    sim::input i3(sys, s3);
    sim::land gate(sys, i1, i2, i3);
    
    // act
    sys->step(1);

    // assert
    EXPECT_EQ(sys->getwirestate(gate.out()).transitionCleared(), expectedState);
}

TEST(land_tests, process)
{
    verifyFunction(wirestate::low(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyFunction(wirestate::high(), wirestate::low(), wirestate::low(), wirestate::low());
    verifyFunction(wirestate::low(), wirestate::high(), wirestate::low(), wirestate::low());
    verifyFunction(wirestate::high(), wirestate::high(), wirestate::low(), wirestate::low());
    verifyFunction(wirestate::low(), wirestate::low(), wirestate::high(), wirestate::low());
    verifyFunction(wirestate::high(), wirestate::low(), wirestate::high(), wirestate::low());
    verifyFunction(wirestate::low(), wirestate::high(), wirestate::high(), wirestate::low());
    verifyFunction(wirestate::high(), wirestate::high(), wirestate::high(), wirestate::high());
}

TEST(and_tests, process_latency)
{
    // arrange
    auto sys = std::make_shared<sim::system>();
    sim::input i1(sys, wirestate::high());
    sim::input i2(sys, wirestate::high());
    sim::land gate(sys, i1, i2);
    gate.setlatency(3);

    // act
    sys->step(1);
    auto s1 = sys->getwirestate(gate);
    sys->step(1);
    auto s2 = sys->getwirestate(gate);
    sys->step(1);
    auto s3 = sys->getwirestate(gate);
    sys->step(1);
    auto s4 = sys->getwirestate(gate);

    // assert
    EXPECT_EQ(s1, wirestate::low());
    EXPECT_EQ(s2, wirestate::low());
    EXPECT_EQ(s3, wirestate::low());
    EXPECT_EQ(s4, wirestate::high());
}

