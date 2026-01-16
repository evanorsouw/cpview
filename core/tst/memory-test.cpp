
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "input.h"
#include "memory.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"

using namespace sim;

TEST(memory_tests, construct)
{
    // arrange
    sim::system sys;

    // act
    sim::memory m1(sys, 2, 3);
    sim::memory m2(sys, "aap", 3, 4);
    sim::memory m3(4, 5, sys.low(), sys.high(), sys.undefined());
    sim::memory m4("aap2", 5, 6, sys.high(), sys.undefined(), sys.low());

    // assert
    ASSERT_THAT(m1.name(), testing::StartsWith("unnamed"));
    ASSERT_EQ(m1.addresslines(), 2);
    ASSERT_EQ(m1.wordsize(), 3);
    ASSERT_EQ(m1.oe().id(), sys.undefined().id());
    ASSERT_EQ(m1.we().id(), sys.undefined().id());
    ASSERT_EQ(m1.cs().id(), sys.undefined().id());

    ASSERT_EQ(m2.name(), "aap");
    ASSERT_EQ(m2.addresslines(), 3);
    ASSERT_EQ(m2.wordsize(), 4);
    ASSERT_EQ(m2.oe().id(), sys.undefined().id());
    ASSERT_EQ(m2.we().id(), sys.undefined().id());
    ASSERT_EQ(m2.cs().id(), sys.undefined().id());

    ASSERT_THAT(m3.name(), testing::StartsWith("unnamed"));
    ASSERT_EQ(m3.addresslines(), 4);
    ASSERT_EQ(m3.wordsize(), 5);
    ASSERT_EQ(m3.oe().id(), sys.low().id());
    ASSERT_EQ(m3.we().id(), sys.high().id());
    ASSERT_EQ(m3.cs().id(), sys.undefined().id());

    ASSERT_EQ(m4.name(), "aap2");
    ASSERT_EQ(m4.addresslines(), 5);
    ASSERT_EQ(m4.wordsize(), 6);
    ASSERT_EQ(m4.oe().id(), sys.high().id());
    ASSERT_EQ(m4.we().id(), sys.undefined().id());
    ASSERT_EQ(m4.cs().id(), sys.low().id());
}

TEST(memory_tests, direct_memory_access1)
{
    // arrange
    sim::system sys;
    sim::memory mem(sys, 2, 19);

    // act
    mem.setword(0, 0x000000);
    mem.setword(1, 0xFFFFFF);
    mem.setword(2, 0xAAAAAA);
    mem.setword(3, 0x555555);
    mem.setword(4, 0x123456);

    // assert
    ASSERT_EQ(mem.getword(0), 0x023456);
    ASSERT_EQ(mem.getword(1), 0x07FFFF);
    ASSERT_EQ(mem.getword(2), 0x02AAAA);
    ASSERT_EQ(mem.getword(3), 0x055555);
    ASSERT_EQ(mem.getword(4), 0x023456);
}

TEST(memory_tests, direct_memory_access2)
{
    // arrange
    sim::system sys;
    sim::memory mem(sys, 2, 3);

    // act
    mem.setword(0, 0x00);
    mem.setword(1, 0xFF);
    mem.setword(2, 0xAA);
    mem.setword(3, 0x55);
    mem.setword(4, 0x56);

    // assert
    ASSERT_EQ(mem.getword(0), 0x06);
    ASSERT_EQ(mem.getword(1), 0x07);
    ASSERT_EQ(mem.getword(2), 0x02);
    ASSERT_EQ(mem.getword(3), 0x05);
    ASSERT_EQ(mem.getword(4), 0x06);
}

static void verifyProcessRead(wirestate cs, wirestate oe, wirestate we, int address, int bit, wirestate expectedOutputState)
{
    // arrange
    sim::system sys;
    sim::memory mem(sys, 2, 3);
    mem.setword(0, 0x00);
    mem.setword(1, 0xFF);
    mem.setword(2, 0xAA);
    mem.setword(3, 0x55);

    mem.setcs(sys.createwire(cs));
    mem.setoe(sys.createwire(oe));
    mem.setwe(sys.createwire(we));

    // act
    mem.setaddress(address);
    auto at = sys.stepTillStable();
    auto value = mem.q()[bit].state();

    // assert
    ASSERT_EQ(value, expectedOutputState);
}

TEST(memory_tests, process_read)
{
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 0, 0, wirestate::low());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 0, 1, wirestate::low());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 0, 2, wirestate::low());

    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 1, 0, wirestate::high());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 1, 1, wirestate::high());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 1, 2, wirestate::high());

    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 2, 0, wirestate::low());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 2, 1, wirestate::high());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 2, 2, wirestate::low());

    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 3, 0, wirestate::high());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 3, 1, wirestate::low());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 3, 2, wirestate::high());

    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 4, 0, wirestate::low());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 4, 1, wirestate::low());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::high(), 4, 2, wirestate::low());
}

TEST(memory_tests, process_read_undefined)
{
    verifyProcessRead(wirestate::undefined(), wirestate::low(), wirestate::high(), 0, 0, wirestate::open());
    verifyProcessRead(wirestate::undefined(), wirestate::low(), wirestate::high(), 0, 1, wirestate::open());
    verifyProcessRead(wirestate::undefined(), wirestate::low(), wirestate::high(), 0, 2, wirestate::open());

    verifyProcessRead(wirestate::low(), wirestate::undefined(), wirestate::high(), 0, 0, wirestate::open());
    verifyProcessRead(wirestate::low(), wirestate::undefined(), wirestate::high(), 0, 1, wirestate::open());
    verifyProcessRead(wirestate::low(), wirestate::undefined(), wirestate::high(), 0, 2, wirestate::open());

    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::undefined(), 0, 0, wirestate::open());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::undefined(), 0, 1, wirestate::open());
    verifyProcessRead(wirestate::low(), wirestate::low(), wirestate::undefined(), 0, 2, wirestate::open());
}

static void verifyProcessWrite(wirestate cs, wirestate oe, wirestate we, int address, int bit, wirestate bitstate, uint64_t expectedWord)
{
    // arrange
    sim::system sys;
    sim::memory mem(sys, 2, 3);
    mem.setword(0, 0x00);
    mem.setword(1, 0xFF);
    mem.setword(2, 0xAA);
    mem.setword(3, 0x55);

    mem.setcs(sys.createwire(cs));
    mem.setoe(sys.createwire(oe));
    mem.setwe(sys.createwire(we));

    // write the same value back with 1 bit changed
    auto data = vector::fromLiteral(sys, 3, mem.getword(address));
    data = data.sub(0, bit).append(sys.createwire(bitstate)).append(data.sub(bit + 1, data.size() - bit - 1));
    mem.setdata(data);

    // act
    mem.setaddress(address);
    sys.step(3);
    auto value = mem.getword(address);

    // assert
    ASSERT_EQ(value, expectedWord);
}

TEST(memory_tests, process_write)
{
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 0, 0, wirestate::high(), 0x1);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 0, 1, wirestate::high(), 0x2);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 0, 2, wirestate::high(), 0x4);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 0, 0, wirestate::low(), 0x0);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 0, 0, wirestate::undefined(), 0x0);

    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 1, 0, wirestate::high(), 0x7);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 1, 1, wirestate::high(), 0x7);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 1, 0, wirestate::low(), 0x6);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 1, 1, wirestate::low(), 0x5);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 1, 2, wirestate::low(), 0x3);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 1, 0, wirestate::undefined(), 0x6);

    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 2, 0, wirestate::high(), 0x3);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 2, 1, wirestate::high(), 0x2);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 2, 2, wirestate::high(), 0x6);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 2, 0, wirestate::low(), 0x2);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 2, 1, wirestate::low(), 0x0);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 2, 2, wirestate::low(), 0x2);
    verifyProcessWrite(wirestate::low(), wirestate::high(), wirestate::low(), 2, 0, wirestate::undefined(), 0x2);
}
