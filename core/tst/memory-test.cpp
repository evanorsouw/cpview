
#include <set>

#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "input.h"
#include "memory.h"
#include "system.h"
#include "testhelper.h"
#include "vector.h"
#include "vectorconnector.h"
#include "wireconnector.h"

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

TEST(memory_tests, process_read_undefined_controls)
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

static void verifyProcessWrite(int address, int ibit, bool bitvalue, uint64_t expectedWord)
{
   // arrange
   sim::system sys;
   sim::memory mem(sys, 2, 3);
   mem.setword(0, 0x0);
   mem.setword(1, 0x7);
   mem.setword(2, 0x2);
   mem.setword(3, 0x5);

   mem.setcs(sys.low());
   mem.setoe(sys.high());
   mem.setwe(sys.low());

   // write the same value back with 1 bit changed
   auto data = vector::fromLiteral(sys, 3, mem.getword(address));
   data = data
      .sub(0, ibit)
      .append(bitvalue ? sys.high() : sys.low())
      .append(data.sub(ibit + 1, data.size() - ibit - 1));
   mem.setdata(data);

   // act
   mem.setaddress(address);
   sys.step(5);
   auto value = mem.getword(address);

   // assert
   ASSERT_EQ(value, expectedWord);
}

TEST(memory_tests, process_write)
{
   verifyProcessWrite(0, 0, 1, 0x1);
   verifyProcessWrite(0, 1, 1, 0x2);
   verifyProcessWrite(0, 2, 1, 0x4);
   verifyProcessWrite(0, 0, 0, 0x0);

   verifyProcessWrite(1, 0, 1, 0x7);
   verifyProcessWrite(1, 1, 1, 0x7);
   verifyProcessWrite(1, 0, 0, 0x6);
   verifyProcessWrite(1, 1, 0, 0x5);
   verifyProcessWrite(1, 2, 0, 0x3);

   verifyProcessWrite(2, 0, 1, 0x3);
   verifyProcessWrite(2, 1, 1, 0x2);
   verifyProcessWrite(2, 2, 1, 0x6);
   verifyProcessWrite(2, 0, 0, 0x2);
   verifyProcessWrite(2, 1, 0, 0x0);
   verifyProcessWrite(2, 2, 0, 0x2);
}

TEST(memory_tests, process_write_undefined_data_random_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::random);
   sim::memory mem(sys, 2, 3);
   mem.setaddress(0);

   mem.setcs(sys.low());
   mem.setoe(sys.high());
   mem.setwe(sys.low());

   auto undefineddata = vector(sys.undefined(), sys.low(), sys.undefined());
   std::set<uint8_t> readdata;

   // act
   for (auto i = 0; i < 100; ++i)
   {
      mem.setdata(undefineddata);
      sys.stepTillStable();
      readdata.insert((uint8_t)mem.getword(0));
   }

   // assert
   EXPECT_GT(readdata.size(), 1);
   EXPECT_FALSE(readdata.contains(2));
   EXPECT_FALSE(readdata.contains(3));
   EXPECT_FALSE(readdata.contains(6));
   EXPECT_FALSE(readdata.contains(7));
}

TEST(memory_tests, process_write_undefined_address_random_behavior)
{
   // arrange
   sim::system sys;
   sys.whenundefined(undefinedbehavior::random);
   sim::memory mem(sys, 3, 4);
   for (int i = 0; i < 8; ++i) mem.setword(i, 0xE);

   mem.setcs(sys.low());
   mem.setoe(sys.high());
   mem.setwe(sys.low());
   mem.setaddress(vector(sys.undefined(), sys.low(), sys.undefined()));

   // act
   for (int i = 0; i < 100; ++i)
   {
      mem.setdata(vector::fromLiteral(sys, 4, 0b0101));
      sys.stepTillStable();
   }

   // assert
   EXPECT_EQ(mem.getword(0), 0x5);
   EXPECT_EQ(mem.getword(1), 0x5);
   EXPECT_EQ(mem.getword(2), 0xE);
   EXPECT_EQ(mem.getword(3), 0xE);
   EXPECT_EQ(mem.getword(4), 0x5);
   EXPECT_EQ(mem.getword(5), 0x5);
   EXPECT_EQ(mem.getword(6), 0xE);
   EXPECT_EQ(mem.getword(7), 0xE);
}

TEST(memory_tests, generateC_allzero_memory)
{
   // arrange
   sim::system sys;
   sim::wireconnector cs(sys);
   sim::wireconnector oe(sys);
   sim::wireconnector we(sys);
   sim::vectorconnector addr(sys, 2);
   sim::vectorconnector data(sys, 4);
   sim::memory mem(2, 4, oe, we, cs);
   mem.setaddress(addr);
   mem.setdata(data);

   // act
   auto ir = mem.generateC()(mem._elementstate.get());
   auto code = ir.code->toC(0);
   auto init = ir.init->toC(0);
   auto vars = ir.vars->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_THAT(code,
      "uint32_t address5 = 0b00;\n"
      "if (get(7)) address5 |= 0b10;\n"
      "if (get(6)) address5 |= 0b01;\n"
      "address5 *= 1;\n"
      "uint64_t word5 = 0;\n"
      "if (((1-get(3))&(1-get(4))&get(5)))\n"
      "{\n"
      "   set(15,mem5[address5] & 0b00001000);\n"
      "   set(14,mem5[address5] & 0b00000100);\n"
      "   set(13,mem5[address5] & 0b00000010);\n"
      "   set(12,mem5[address5++] & 0b00000001);\n"
      "}\n"
      "else\n"
      "{\n"
      "   set(15,0);\n"
      "   set(14,0);\n"
      "   set(13,0);\n"
      "   set(12,0);\n"
      "}\n"
      "if (((1-get(3))&(1-get(5))))\n"
      "{\n"
      "   uint8_t word;\n"
      "   word = 0;\n"
      "   if (get(11)) word |= 0b00001000;\n"
      "   if (get(10)) word |= 0b00000100;\n"
      "   if (get(9)) word |= 0b00000010;\n"
      "   if (get(8)) word |= 0b00000001;\n"
      "   mem5[address5++] = word;\n"
      "}\n");
   EXPECT_EQ(init, "");
   EXPECT_THAT(vars, "static uint8_t mem5[4];");
}

TEST(memory_tests, generateC_memory_filled_with_data)
{
   // arrange
   sim::system sys;
   sim::wireconnector cs(sys);
   sim::wireconnector oe(sys);
   sim::wireconnector we(sys);
   sim::vectorconnector addr(sys, 4);
   sim::vectorconnector data(sys, 8);
   sim::memory mem(4, 8, oe, we, cs);
   mem.setaddress(addr);
   mem.setdata(data);
   mem.setword(0, 0x00);
   mem.setword(1, 0x55);
   mem.setword(2, 0xAA);
   mem.setword(3, 0xFF);
   mem.setword(15, 0x01);

   // act
   auto ir = mem.generateC()(mem._elementstate.get());
   auto init = ir.init->toC(0);

   // assert
   // init should contain initialization for non-zero bytes
   EXPECT_THAT(init,
      "static const uint8_t delta5_1[] = {\n"
      "   0x55,0xAA,0xFF\n"
      "};\n"
      "memcpy(mem5 + 1, delta5_1, 3);\n"
      "mem5[15] = 0x01;\n");
}

TEST(memory_tests, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   sim::memory mem(sys, 2, 4);
   mem.setword(0, 0b1010);
   mem.setcs(sys.low());
   mem.setoe(sys.low());
   mem.setwe(sys.high());
   mem.setaddress(0);
   sys.stepTillStable();

   // act
   auto v = mem.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001010);
}

TEST(memory_tests, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   sim::memory mem(sys, 2, 4);
   mem.setword(0, 0b1010);
   mem.setcs(sys.low());
   mem.setoe(sys.low());
   mem.setwe(sys.high());
   mem.setaddress(0);
   sys.stepTillStable();

   // act
   auto v = mem.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111010);
}

TEST(memory_tests, vector_extensions_append)
{
   // arrange
   sim::system sys;
   sim::memory mem(sys, 2, 4);
   mem.setword(0, 0b0011);
   mem.setcs(sys.low());
   mem.setoe(sys.low());
   mem.setwe(sys.high());
   mem.setaddress(0);
   sys.stepTillStable();

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = mem.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(memory_tests, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   sim::memory mem(sys, 2, 4);
   mem.setword(0, 0b0011);
   mem.setcs(sys.low());
   mem.setoe(sys.low());
   mem.setwe(sys.high());
   mem.setaddress(0);
   sys.stepTillStable();

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = mem.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(memory_tests, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   sim::memory mem(sys, 2, 8);
   mem.setword(0, 0b10110011);
   mem.setcs(sys.low());
   mem.setoe(sys.low());
   mem.setwe(sys.high());
   mem.setaddress(0);
   sys.stepTillStable();

   // act
   auto v1 = mem.sub(0, 4);
   auto v2 = mem.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}

