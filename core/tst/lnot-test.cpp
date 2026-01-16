//
//#include <memory>
//#include "gtest/gtest.h"
//#include "input.h"
//#include "lnot.h"
//#include "system.h"
//
//
//#include "wirestate.h"
//
//using namespace sim;
//TEST(lnot_tests, construct_wires)
//{
//    // arrange
//    sim::system sys;
//
//    auto i1 = sys.high();
//
//    // act
//    sim::lnot gate(i1);
//
//    // assert
//    ASSERT_EQ(gate.name(), "unnamed0000");
//    ASSERT_EQ(gate.getninputs(), 1u);
//    ASSERT_EQ(gate.getnoutputs(), 1u);
//}
//
//static void verifyProcess(wirestate s, wirestate expectedState)
//{
//    // arrange
//    sim::system sys;
//    sim::input i(sys, s);
//    sim::lnot gate(i);
//    sys.step(1);
//
//    // act
//    sys.step(1);
//
//    // assert
//    EXPECT_EQ(sys.getwirestate(gate.q()).transitionCleared(), expectedState);
//}
//
//TEST(lnot_tests, process)
//{
//    verifyProcess(wirestate::low(), wirestate::high());
//    verifyProcess(wirestate::high(), wirestate::low());
//}
//
//TEST(lnot_tests, process_latency)
//{
//    // arrange
//    sim::system sys;
//    sim::input w(sys, wirestate::high());
//    sim::lnot gate(w);
//    gate.setlatency(3);
//    sys.step(1);
//
//    // act
//    sys.step(1);
//    auto s1 = sys.getwirestate(gate);
//    sys.step(1);
//    auto s2 = sys.getwirestate(gate);
//    sys.step(1);
//    auto s3 = sys.getwirestate(gate);
//
//    // assert
//    EXPECT_EQ(s1, wirestate::undefined());
//    EXPECT_EQ(s2, wirestate::undefined());
//    EXPECT_EQ(s3, wirestate::low());
//}
//
//TEST(lnot_tests, stream_out)
//{
//    // arrange
//    std::stringstream ss;
//    sim::system sys;
//    sim::input i(sys, wirestate::high());
//    sim::lnot gate(i);
//
//    // act
//    ss << gate;
//    sys.step(1);
//    ss << gate;
//
//    i = wirestate::low();
//    sys.step(1);
//    ss << gate;
//
//    i = wirestate::high();
//    sys.step(1);
//    ss << gate;
//
//    sys.step(1);
//    ss << gate;
//
//    // assert
//    ASSERT_EQ(ss.str(), "??010");
//}
//
