
#include <memory>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "adder.h"
#include "clock.h"
#include "input.h"
#include "extensions.h"
#include "vectorconnector.h"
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
   ASSERT_EQ(a1.a().getvalue(), 19);
   ASSERT_EQ(a1.b().getvalue(), 62);
   ASSERT_EQ(a1.cin().state().logicstate(), 0);
   ASSERT_EQ(a1.getninputs(), 13);
   ASSERT_EQ(a1.getnoutputs(), 8);

   ASSERT_EQ(a2.name(), "aap1");
   ASSERT_EQ(a2.a().getvalue(), 62);
   ASSERT_EQ(a2.b().getvalue(), 19);
   ASSERT_EQ(a2.cin().state().logicstate(), 0);
   ASSERT_EQ(a2.getninputs(), 13);
   ASSERT_EQ(a2.getnoutputs(), 8);

   ASSERT_THAT(a3.name(), testing::StartsWith("unnamed"));
   ASSERT_EQ(a3.a().getvalue(), 19);
   ASSERT_EQ(a3.b().getvalue(), 62);
   ASSERT_EQ(a3.cin().state().logicstate(), 0);
   ASSERT_EQ(a3.getninputs(), 13);
   ASSERT_EQ(a3.getnoutputs(), 8);

   ASSERT_EQ(a4.name(), "aap2");
   ASSERT_EQ(a4.a().getvalue(), 19);
   ASSERT_EQ(a4.b().getvalue(), 19);
   ASSERT_EQ(a4.cin().state().logicstate(), 1);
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
   verifyProcessOk(31, 1, 0, 32, 0, 1);
}

static void verifyProcessUndefined(
   int bita0, int bitb0, int cin,
   std::optional<sim::uint128_t> expectedout, int expectedcout)
{
   // arrange
   sim::system sys;
   auto v1 = sys.createwire(sim::wirestate::logicstate(bita0)).extend(6);
   auto v2 = sys.createwire(sim::wirestate::logicstate(bitb0)).extend(6);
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

TEST(adder_test, generateC_all_literal)
{
   // arrange
   sim::system sys;
   auto add = sim::adder(sim::vector::fromLiteral(sys, 4, 3), sim::vector::fromLiteral(sys, 4, 8), sys.high());

   // act
   auto ir = add.generateC()(add._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "uint32_t a0 = 0b00011;\n"
      "uint32_t b0 = 0b01000;\n"
      "uint32_t c0 = 0b1;\n"
      "auto sum0 = a0 + b0 + c0;\n"
      "set(7,(sum0 & 0b10000)?1:0);\n"
      "set(6,(sum0 & 0b01000)?1:0);\n"
      "set(5,(sum0 & 0b00100)?1:0);\n"
      "set(4,(sum0 & 0b00010)?1:0);\n"
      "set(3,(sum0 & 0b00001)?1:0);\n"
      "auto sign0 = 0b1000;\n"
      "auto overflow0 = (((a0&sign0)==(b0&sign0)) && ((a0&sign0)!=(sum0&sign0)))?1:0;\n"
      "set(8,overflow0);\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(adder_test, generateC_all_wires)
{
   // arrange
   sim::system sys;
   sim::vectorconnector bits(sys, 9);
   auto add = sim::adder(bits.sub(0, 4), bits.sub(4, 4), bits[8]);

   // act
   auto ir = add.generateC()(add._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "uint32_t a1 = 0b00000;\n"
      "if (get(6)) a1 |= 0b01000;\n"
      "if (get(5)) a1 |= 0b00100;\n"
      "if (get(4)) a1 |= 0b00010;\n"
      "if (get(3)) a1 |= 0b00001;\n"
      "uint32_t b1 = 0b00000;\n"
      "if (get(10)) b1 |= 0b01000;\n"
      "if (get(9)) b1 |= 0b00100;\n"
      "if (get(8)) b1 |= 0b00010;\n"
      "if (get(7)) b1 |= 0b00001;\n"
      "uint32_t c1 = 0b0;\n"
      "if (get(11)) c1 |= 0b1;\n"
      "auto sum1 = a1 + b1 + c1;\n"
      "set(16,(sum1 & 0b10000)?1:0);\n"
      "set(15,(sum1 & 0b01000)?1:0);\n"
      "set(14,(sum1 & 0b00100)?1:0);\n"
      "set(13,(sum1 & 0b00010)?1:0);\n"
      "set(12,(sum1 & 0b00001)?1:0);\n"
      "auto sign1 = 0b1000;\n"
      "auto overflow1 = (((a1&sign1)==(b1&sign1)) && ((a1&sign1)!=(sum1&sign1)))?1:0;\n"
      "set(17,overflow1);\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(adder_test, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   auto add = sim::adder(sim::vector::fromLiteral(sys, 4, 5), sim::vector::fromLiteral(sys, 4, 3));
   sys.stepTillStable();  // q = 8 (0b1000)

   // act
   auto v = add.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001000);
}

TEST(adder_test, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   auto add = sim::adder(sim::vector::fromLiteral(sys, 4, 5), sim::vector::fromLiteral(sys, 4, 3));
   sys.stepTillStable();  // q = 8 (0b1000), MSB = 1

   // act
   auto v = add.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111000);
}

TEST(adder_test, vector_extensions_append)
{
   // arrange
   sim::system sys;
   auto add = sim::adder(sim::vector::fromLiteral(sys, 4, 1), sim::vector::fromLiteral(sys, 4, 2));
   sys.stepTillStable();  // q = 3 (0b0011)

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = add.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(adder_test, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   auto add = sim::adder(sim::vector::fromLiteral(sys, 4, 1), sim::vector::fromLiteral(sys, 4, 2));
   sys.stepTillStable();  // q = 3 (0b0011)

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = add.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(adder_test, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   auto add = sim::adder(sim::vector::fromLiteral(sys, 8, 0b10110011), sim::vector::fromLiteral(sys, 8, 0));
   sys.stepTillStable();

   // act
   auto v1 = add.sub(0, 4);
   auto v2 = add.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}
