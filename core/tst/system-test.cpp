//
//#include <memory>
//#include "gtest/gtest.h"
//#include "gmock/gmock.h"
//#include "system.h"
//#include "testhelper.h"
//
//using namespace sim;
//
//TEST(system_tests, state_of_copy_construction)
//{
//    // arrange
//    sim::system sys1;
//
//    // act
//    auto sys2 = sim::system(sys1);
//
//    // assert
//    EXPECT_EQ(sys1.state().get(), sys2.state().get());
//}
//
//TEST(system_tests, default_wires)
//{
//    // arrange
//    sim::system sys;
//    sys.step(1);
//
//    // act
//    auto low = sys.low();
//    auto high = sys.high();
//    auto undef = sys.undefined();
//
//    // assert
//    EXPECT_EQ(low.id(), 0);
//    EXPECT_EQ(high.id(), 1);
//    EXPECT_EQ(undef.id(), 2);
//    EXPECT_EQ(sys.getwirestate(low), wirestate::low());
//    EXPECT_EQ(sys.getwirestate(high), wirestate::high());
//    EXPECT_EQ(sys.getwirestate(undef), wirestate::undefined());
//}
//
//TEST(system_tests, createwire)
//{
//    // arrange
//    sim::system sys;
//
//    // act
//    auto w1 = sys.createwire();
//    auto w2 = sys.createwire();
//
//    // assert
//    EXPECT_NE(w1.id(), w2.id());
//    EXPECT_EQ(sys.getwirestate(w1), wirestate::undefined());
//    EXPECT_EQ(sys.getwirestate(w2), wirestate::undefined());
//}
//
//static void verifySetWireState(wirestate initialState, std::string expected)
//{
//    // arrange
//    sim::system sys;
//    auto w1 = sys.createwire();
//
//    sys.setwirestate(w1, initialState, 0);
//    sys.step(1);
//
//    auto expectedStates = stringToWirestate(expected);
//
//    // act
//    sys.setwirestate(w1, initialState.inverted(), 3);
//
//    std::vector<wirestate> states;
//    for (int i = 0; i < 5; ++i)
//    {
//        sys.step(1);
//        auto s = sys.getwirestate(w1);
//        states.push_back(s);
//    }
//
//    // assert
//    EXPECT_THAT(states, testing::ElementsAreArray(expectedStates));
//}
//
//TEST(system_tests, setwirestate)
//{
//    verifySetWireState(wirestate::low(), "lllHh");
//    verifySetWireState(wirestate::high(), "hhhLl");
//}
//
//
