
#include "gtest/gtest.h"
#include "section.h"

using namespace assembler;

TEST(section, construct_defaults)
{
   // arrange
   // act
   Section s(1);

   // assert
   EXPECT_EQ(s.offset(), 1);
}

TEST(section, add_cannot_add_above_max_address_default_max)
{
   // arrange
   Section s(1);
   bool allok = true;

   // act
   for (int i = 0; i < 65535; ++i)
      allok &= s.add(0);

   // assert
   EXPECT_TRUE(allok);
}

TEST(section, construct_all_arguments)
{
   // arrange

   // act
   Section s(1, 2);

   EXPECT_EQ(s.offset(), 1);
}

TEST(section, add_cannot_add_above_max_address_explicit_max)
{
   // arrange
   Section s(1, 3);
   bool allok = true;

   // act
   allok &= s.add(1);
   allok &= s.add(2);
   allok &= s.add(3);
   allok &= !s.add(4);

   // assert
   EXPECT_TRUE(allok);
}

TEST(section, data)
{
   // arrange
   Section s(23);
   bool allok = true;

   // act
   allok &= s.add(1);
   allok &= s.add(2);
   allok &= s.add(3);
   allok &= s.add(4);

   // assert
   EXPECT_EQ(s.data(), std::vector<uint8_t>({1,2,3,4}));
}

TEST(section, address)
{
   // arrange
   Section s(23);
   s.add(1);
   s.add(2);

   // act
   auto address = s.address();
   
   // assert
   EXPECT_EQ(address, 25);
}