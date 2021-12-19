
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "input.h"
#include "mux.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"

using namespace sim;

TEST(mux_tests, construct_count)
{
    // arrange
    sim::system sys;

    // act
    sim::mux mux1(sys, 8, 2);
    sim::mux mux2(sys, "aap", 2, 8);

    // assert
    ASSERT_EQ(mux1.name(), "unnamed0000");
    ASSERT_EQ(mux1.getninputs(), 34u);
    ASSERT_EQ(mux1.getnoutputs(), 8u);
    ASSERT_EQ(mux2.name(), "aap");
    ASSERT_EQ(mux2.getninputs(), 520u);
    ASSERT_EQ(mux2.getnoutputs(), 2);
}

static void mux_select(sim::mux mux, std::vector<int> values, sim::vector selector, std::string expected)
{
    // arrange
    for (auto i = 0u; i < values.size(); ++i)
    {
        auto value = values[i];
        auto mask = 1u;
        sim::vector v(mux.getsystem(), mux.q().size());
        for (auto j = mux.q().size(); j-->0; )
        {
            v[j] = sim::input(mux.getsystem(), (value & mask) ? wirestate::high() : wirestate::low());
            mask <<= 1;
        }
        mux.setin(i, v);
    }
    mux.setsel(selector);

    auto expectedStates = sim::stringToWirestate(expected, false);

    // act
    mux.getsystem().step(2);

    // assert
    std::vector<wirestate> states;
    for (int i = 0; i < mux.q().size(); ++i)
    {
        states.push_back(mux.q()[i].state());
    }
    EXPECT_THAT(states, testing::ElementsAreArray(expectedStates));
}

TEST(mux_tests, select)
{
    sim::system sys;

    mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys, sys.low(), sys.low()), "lllh");
    mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys, sys.low(), sys.high()), "llhl");
    mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys, sys.high(), sys.low()), "llhh");
    mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys, sys.high(), sys.high()), "lhll");

    mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys, sys.low(), sys.low()), "llllllll");
    mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys, sys.low(), sys.high()), "hhhhhhhh");
    mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys, sys.high(), sys.low()), "hhhhhlhl");
    mux_select(sim::mux(sys, 8, 2), { 0x00,0xFF,0xFA,0x0A }, sim::vector(sys, sys.high(), sys.high()), "llllhlhl");
}

TEST(mux_tests, select_selector_undefined)
{
    sim::system sys;

    mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys, sys.undefined(), sys.low()), "xxxx");
    mux_select(sim::mux(sys, 4, 2), { 1,2,3,4 }, sim::vector(sys, sys.low(), sys.undefined()), "xxxx");
}

TEST(mux_tests, select_input_undefined)
{
    // arrange
    sim::system sys;
    sim:mux mux(sys, 4, 1);

    mux.setin(0, stringToVector(sys, "lxhl"));
    mux.setin(1, stringToVector(sys, "hllh"));

    // act
    mux.setsel(sim::stringToVector(sys, "l"));
    sys.step(2);
    auto v0 = vectorToString(mux.q());

    mux.setsel(sim::stringToVector(sys, "h"));
    sys.step(2);
    auto v1 = vectorToString(mux.q());

    // assert
    EXPECT_THAT(v0, "LxHL");
    EXPECT_THAT(v1, "HLLH");
}

TEST(mux_tests, stream_out)
{
    // arrange
    std::stringstream ss;
    sim::system sys;
    sim::input i(sys, wirestate::low());
    sim::mux m(sys, 3, 1);
    m.setin(0, sim::vector(sys, sys.low(), sys.low(), sys.low()));
    m.setin(1, sim::vector(sys, sys.high(), sys.high(), sys.high()));
    m.setsel(sim::vector(sys,i));

    // act
    ss << m;
    sys.step(1);
    ss << m;

    i = wirestate::high();
    sys.step(1);
    ss << m;

    sys.step(1);
    ss << m;

    // assert
    ASSERT_EQ(ss.str(), "??????000111");
}

