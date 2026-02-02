
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define private public
#include "testhelper.h"
#include "vector.h"
#include "vectorconnector.h"

using namespace sim;

TEST(vectorconnector_tests, construction_default)
{
   // arrange
   sim::system sys;

   // act
   vectorconnector vc(sys, 3);

   // assert
   EXPECT_EQ(vc.name(), "unnamed0000");
   std::stringstream ss;
   ss << vc.q();
   EXPECT_EQ(ss.str(), "...(?)");
}

TEST(vectorconnector_tests, construction_with_name)
{
   // arrange/act
   vectorconnector vc(sim::system(), "test", 16);

   // assert
   EXPECT_EQ(vc.name(), "test");
   EXPECT_EQ(vc.size(), 16);
}

TEST(vectorconnector_tests, get_output_vector)
{
   // arrange
   sim::system sys;
   vector source({ sys.low(), sys.low(), sys.high(), sys.low() });
   vectorconnector vc(sys, 4);
   vc.connect(source);

   // act
   vector output = vc.q();

   sys.stepTillStable();

   // assert 
   EXPECT_EQ(sim::vectorToString(output), "LLHL");
}

TEST(vectorconnector_tests, vector_cast_operator)
{
   // arrange
   vectorconnector vc(sim::system(), 4);

   // act
   vector output = static_cast<vector>(vc);

   EXPECT_EQ(vc.q(), output);
}

TEST(vectorconnector_tests, index_operator_valid)
{
   vectorconnector vc(sim::system(), 8);
   EXPECT_NO_THROW({
       wire w = vc[0];
       wire w2 = vc[7];
      });
}

TEST(vectorconnector_tests, index_operator_out_of_range)
{
   vectorconnector vc(sim::system(), 8);
   EXPECT_THROW(vc[8], std::invalid_argument);
   EXPECT_THROW(vc[100], std::invalid_argument);
}

TEST(vectorconnector_tests, connect_matching_size)
{
   sim::system sys;
   vectorconnector vc(sys, 4);
   vector source(sys, 4);

   EXPECT_NO_THROW(vc.connect(source));
}

TEST(vectorconnector_tests, connect_mismatched_size)
{
   sim::system sys;
   vectorconnector vc(sys, 4);
   vector source(sys, 8);

   EXPECT_THROW(vc.connect(source), std::invalid_argument);
}

TEST(vectorconnector_tests, connect_assignment_operator)
{
   sim::system sys;
   vectorconnector vc(sys, 4);
   vector source({ sys.low(), sys.high(), sys.undefined(), sys.low() });

   EXPECT_NO_THROW(vc = source);
   EXPECT_EQ(vc.in(), source);
}

TEST(vectorconnector_tests, size_various_widths)
{
   // arrange
   sim::system sys;

   // act
   vectorconnector vc1(sys, 1);
   vectorconnector vc8(sys, 8);
   vectorconnector vc32(sys, 32);
   vectorconnector vc128(sys, 128);

   // assert
   EXPECT_EQ(vc1.size(), 1);
   EXPECT_EQ(vc8.size(), 8);
   EXPECT_EQ(vc32.size(), 32);
   EXPECT_EQ(vc128.size(), 128);
}

TEST(vectorconnector_tests, reconnect_different_source)
{
   // arrange
   sim::system sys;
   vector source1({ sys.low(), sys.high(), sys.low() });
   vector source2({ sys.high(), sys.low(), sys.high() });

   vectorconnector vc(sys, 3);
   vc.connect(source1);

   // act
   vc.connect(source2);
   sys.stepTillStable();

   // assert
   EXPECT_EQ(sim::vectorToString(vc.q()), sim::vectorToString(source2));
}

TEST(vectorconnector_tests, all_indices_accessible)
{
   // arrange
   vectorconnector vc(sim::system(), 8);

   // act/assert
   for (uint32_t i = 0; i < 8; ++i)
   {
      EXPECT_NO_THROW(vc[i]);
   }
}

TEST(vectorconnector_tests, generateC_unconnected)
{
   // arrange
   sim::system sys;
   sim::vectorconnector con(sys, 5);

   // act
   auto ir = con.generateC()(con._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "set(3,get(2));\n"
      "set(4,get(2));\n"
      "set(5,get(2));\n"
      "set(6,get(2));\n"
      "set(7,get(2));\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(vectorconnector_tests, generateC_connected)
{
   // arrange
   sim::system sys;
   sim::vectorconnector conin(sys, 5);
   sim::vectorconnector con(sys, 5);
   con.connect(conin);

   // act
   auto ir = con.generateC()(con._elementstate.get());
   auto code = ir.code->toC(0);

   // assert
   EXPECT_EQ(ir.clockid, 0);
   EXPECT_EQ(code,
      "set(8,get(3));\n"
      "set(9,get(4));\n"
      "set(10,get(5));\n"
      "set(11,get(6));\n"
      "set(12,get(7));\n");
   EXPECT_EQ(ir.init, nullptr);
   EXPECT_EQ(ir.vars, nullptr);
}

TEST(vectorconnector_tests, vector_extensions_extend)
{
   // arrange
   sim::system sys;
   sim::vectorconnector vc(sys, 4);
   vc.connect(sim::vector::fromLiteral(sys, 4, 0b1010));
   sys.stepTillStable();

   // act
   auto v = vc.extend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00001010);
}

TEST(vectorconnector_tests, vector_extensions_signextend)
{
   // arrange
   sim::system sys;
   sim::vectorconnector vc(sys, 4);
   vc.connect(sim::vector::fromLiteral(sys, 4, 0b1010));
   sys.stepTillStable();

   // act
   auto v = vc.signextend(8);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11111010);
}

TEST(vectorconnector_tests, vector_extensions_append)
{
   // arrange
   sim::system sys;
   sim::vectorconnector vc(sys, 4);
   vc.connect(sim::vector::fromLiteral(sys, 4, 0b0011));
   sys.stepTillStable();

   auto va = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = vc.append(va);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b11010011);
}

TEST(vectorconnector_tests, vector_extensions_prepend)
{
   // arrange
   sim::system sys;
   sim::vectorconnector vc(sys, 4);
   vc.connect(sim::vector::fromLiteral(sys, 4, 0b0011));
   sys.stepTillStable();

   auto vp = sim::vector::fromLiteral(sys, 4, 0b1101);

   // act
   auto v = vc.prepend(vp);

   // assert
   EXPECT_EQ(v.size(), 8u);
   EXPECT_EQ(v.getvalue().value(), 0b00111101);
}

TEST(vectorconnector_tests, vector_extensions_sub)
{
   // arrange
   sim::system sys;
   sim::vectorconnector vc(sys, 8);
   vc.connect(sim::vector::fromLiteral(sys, 8, 0b10110011));
   sys.stepTillStable();

   // act
   auto v1 = vc.sub(0, 4);
   auto v2 = vc.sub(4, 4);

   // assert
   EXPECT_EQ(v1.size(), 4u);
   EXPECT_EQ(v1.getvalue().value(), 0b0011);
   EXPECT_EQ(v2.size(), 4u);
   EXPECT_EQ(v2.getvalue().value(), 0b1011);
}
