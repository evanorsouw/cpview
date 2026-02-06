
#include "gtest/gtest.h"
#include "assembler.h"
#include <filesystem>
#include <fstream>
#include <sstream>

using namespace assembler;

class AssemblerTest : public ::testing::Test
{
protected:
   static std::string readFileToString(const std::filesystem::path& p)
   {
      std::ifstream f(p);
      if (!f)
         return std::string();
      return std::string((std::istreambuf_iterator<char>(f)), {});
   }

   static std::string getCPUUCode()
   {
      namespace fs = std::filesystem;
      fs::path pwd = fs::current_path();

      // Walk upwards and look for cpu/ucode.json relative to each ancestor
      for (fs::path p = pwd; ; p = p.parent_path())
      {
         fs::path candidate = p / "cpu" / "ucode.json";
         if (fs::exists(candidate))
         {
            auto s = readFileToString(candidate);
            if (!s.empty()) return s;
         }
         if (p == p.root_path()) break;
      }
      return std::string();
   }

   Assembler createAssembler() { return Assembler(getCPUUCode()); }
};

// =============================================================================
// Empty and whitespace-only programs
// =============================================================================

TEST_F(AssemblerTest, empty_program)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(""));
   EXPECT_EQ(a.sections().size(), 0);
}

TEST_F(AssemblerTest, whitespace_only)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble("   \n\n   \n"));
   EXPECT_EQ(a.sections().size(), 0);
}

// =============================================================================
// Comments
// =============================================================================

TEST_F(AssemblerTest, comment_only_line)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble("; this is a comment\n"));
   EXPECT_EQ(a.sections().size(), 0);
}

TEST_F(AssemblerTest, comment_after_instruction)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\nnop ; this is a comment\n"));
   EXPECT_EQ(a.sections().size(), 1);
   EXPECT_EQ(a.sections()[0].data()[0], 0x00);
}

// =============================================================================
// Org directive
// =============================================================================

TEST_F(AssemblerTest, org_directive_hex)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\n"));
   EXPECT_EQ(a.sections().size(), 1);
   EXPECT_EQ(a.sections()[0].offset(), 0x1000);
}

TEST_F(AssemblerTest, org_directive_hex_0x)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org 0x2000\n"));
   EXPECT_EQ(a.sections().size(), 1);
   EXPECT_EQ(a.sections()[0].offset(), 0x2000);
}

TEST_F(AssemblerTest, org_directive_decimal)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org 4096\n"));
   EXPECT_EQ(a.sections().size(), 1);
   EXPECT_EQ(a.sections()[0].offset(), 4096);
}

TEST_F(AssemblerTest, org_directive_case_insensitive)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".ORG $1000\n"));
   EXPECT_EQ(a.sections().size(), 1);
   EXPECT_EQ(a.sections()[0].offset(), 0x1000);
}

TEST_F(AssemblerTest, multiple_org_directives)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\n.byte $FF\n.org $2000\n.byte $EE\n"));
   EXPECT_EQ(a.sections().size(), 2);
   EXPECT_EQ(a.sections()[0].offset(), 0x1000);
   EXPECT_EQ(a.sections()[1].offset(), 0x2000);
}

// =============================================================================
// Byte directive
// =============================================================================

TEST_F(AssemblerTest, byte_directive_single_hex)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte $12\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12}));
}

TEST_F(AssemblerTest, byte_directive_multiple)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte $12, $34, $56\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34, 0x56}));
}

TEST_F(AssemblerTest, byte_directive_decimal)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte 100\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({100}));
}

TEST_F(AssemblerTest, byte_directive_negative)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte -1\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0xFF}));
}

TEST_F(AssemblerTest, byte_directive_binary)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte %10101010\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0xAA}));
}

TEST_F(AssemblerTest, byte_directive_out_of_range_error)
{
   auto a = createAssembler();
   EXPECT_FALSE(a.assemble(".org $0000\n.byte 256\n"));
}

// =============================================================================
// Word directive
// =============================================================================

TEST_F(AssemblerTest, word_directive_single)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.word $1234\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34}));
}

TEST_F(AssemblerTest, word_directive_multiple)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.word $1234, $5678\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34, 0x56, 0x78}));
}

TEST_F(AssemblerTest, word_directive_decimal)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.word 4660\n")); // 4660 = 0x1234
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34}));
}

TEST_F(AssemblerTest, word_directive_out_of_range_error)
{
   auto a = createAssembler();
   EXPECT_FALSE(a.assemble(".org $0000\n.word 65536\n"));
}

// =============================================================================
// Dword directive
// =============================================================================

TEST_F(AssemblerTest, dword_directive_single)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.dword $12345678\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34, 0x56, 0x78}));
}

TEST_F(AssemblerTest, dword_directive_multiple)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.dword $12345678, $AABBCCDD\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34, 0x56, 0x78, 0xAA, 0xBB, 0xCC, 0xDD}));
}

// =============================================================================
// Labels
// =============================================================================

TEST_F(AssemblerTest, label_definition)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\nlabel:\nnop\n"));
   EXPECT_EQ(a.sections()[0].offset(), 0x1000);
}

TEST_F(AssemblerTest, label_with_instruction_on_same_line)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\nlabel: nop\n"));
   EXPECT_EQ(a.sections()[0].data().size(), 1);
}

TEST_F(AssemblerTest, label_reference_forward)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\njmp target\ntarget: nop\n"));
   auto& data = a.sections()[0].data();
   // jmp opcode + 2 bytes address (0x1002 for target)
   EXPECT_GE(data.size(), 3);
}

TEST_F(AssemblerTest, label_reference_backward)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\nstart: nop\njmp start\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 4);
}

TEST_F(AssemblerTest, label_underscore_allowed)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\n_my_label:\nnop\n"));
}

TEST_F(AssemblerTest, label_alphanumeric)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $1000\nlabel123:\nnop\n"));
}

// =============================================================================
// Assignments
// =============================================================================

TEST_F(AssemblerTest, assignment_simple)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble("value = $1234\n.org $0000\n.word value\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34}));
}

TEST_F(AssemblerTest, assignment_used_in_org)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble("base = $2000\n.org base\n.byte $FF\n"));
   EXPECT_EQ(a.sections()[0].offset(), 0x2000);
}

TEST_F(AssemblerTest, assignment_case_insensitive)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble("VALUE = $1234\n.org $0000\n.word value\n"));
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x12, 0x34}));
}

// =============================================================================
// Instructions - NOP
// =============================================================================

TEST_F(AssemblerTest, nop_instruction)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nnop\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x00);
}

TEST_F(AssemblerTest, nop_case_insensitive)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nNOP\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x00);
}

// =============================================================================
// Operand types - Immediate
// =============================================================================

TEST_F(AssemblerTest, immediate_8bit_hex)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, #$42\n"));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[0], 0x01); // mov a, #8 opcode
   EXPECT_EQ(data[1], 0x42);
}

TEST_F(AssemblerTest, immediate_8bit_decimal)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, #100\n"));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[1], 100);
}

TEST_F(AssemblerTest, immediate_16bit_hex)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov x, #$1234\n"));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[0], 0x02); // mov x, #16 opcode
   EXPECT_EQ(data[1], 0x12);
   EXPECT_EQ(data[2], 0x34);
}

TEST_F(AssemblerTest, immediate_16bit_for_y)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov y, #$ABCD\n"));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[0], 0x03); // mov y, #16 opcode
   EXPECT_EQ(data[1], 0xAB);
   EXPECT_EQ(data[2], 0xCD);
}

// =============================================================================
// Operand types - Register
// =============================================================================

TEST_F(AssemblerTest, register_a)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\npsh a\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x09); // psh a opcode
}

TEST_F(AssemblerTest, register_f)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\npsh f\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x0A); // psh f opcode
}

TEST_F(AssemblerTest, register_all)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\npsh all\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x0B); // psh all opcode
}

TEST_F(AssemblerTest, register_x_to_sp)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov sp, x\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x06); // mov sp, x opcode
}

TEST_F(AssemblerTest, register_sp_to_x)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov x, sp\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x04); // mov x, sp opcode
}

// =============================================================================
// Operand types - Direct addressing
// =============================================================================

TEST_F(AssemblerTest, direct_address)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, $1234\n"));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[0], 0x10); // mov a, 16 opcode
   EXPECT_EQ(data[1], 0x12);
   EXPECT_EQ(data[2], 0x34);
}

TEST_F(AssemblerTest, direct_address_with_label)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble("data = $4000\n.org $0000\nmov a, data\n"));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[1], 0x40);
   EXPECT_EQ(data[2], 0x00);
}

// =============================================================================
// Operand types - Direct indexed
// =============================================================================

TEST_F(AssemblerTest, direct_indexed_x)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, $1234+x\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 3);
   EXPECT_EQ(data[1], 0x12);
   EXPECT_EQ(data[2], 0x34);
}

TEST_F(AssemblerTest, direct_indexed_y)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, $1234+y\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 3);
   EXPECT_EQ(data[1], 0x12);
   EXPECT_EQ(data[2], 0x34);
}

// =============================================================================
// Operand types - Indirect
// =============================================================================

TEST_F(AssemblerTest, indirect_address)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [$1234]\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 3);
   EXPECT_EQ(data[1], 0x12);
   EXPECT_EQ(data[2], 0x34);
}

// =============================================================================
// Operand types - Indexed indirect
// =============================================================================

TEST_F(AssemblerTest, indexed_indirect_x)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [$1234+x]\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 3);
   EXPECT_EQ(data[1], 0x12);
   EXPECT_EQ(data[2], 0x34);
}

TEST_F(AssemblerTest, indexed_indirect_y)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [$1234+y]\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 3);
   EXPECT_EQ(data[1], 0x12);
   EXPECT_EQ(data[2], 0x34);
}

// =============================================================================
// Operand types - Register indirect
// =============================================================================

TEST_F(AssemblerTest, register_indirect_x)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [x]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 1);
}

TEST_F(AssemblerTest, register_indirect_y)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [y]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 1);
}

// =============================================================================
// Operand types - Post increment
// =============================================================================

TEST_F(AssemblerTest, post_increment_x)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [x+]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 1);
}

TEST_F(AssemblerTest, post_increment_y)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [y+]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 1);
}

// =============================================================================
// Operand types - Pre decrement
// =============================================================================

TEST_F(AssemblerTest, pre_decrement_x)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [-x]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 1);
}

TEST_F(AssemblerTest, pre_decrement_y)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [-y]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 1);
}

// =============================================================================
// Operand types - Stack relative
// =============================================================================

TEST_F(AssemblerTest, stack_relative)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [sp+4]\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 2);
}

TEST_F(AssemblerTest, stack_relative_hex)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [sp+$10]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 2);
}

// =============================================================================
// Operand types - PC relative
// =============================================================================

TEST_F(AssemblerTest, pc_relative_positive)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [pc+4]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 2);
}

TEST_F(AssemblerTest, pc_relative_negative)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, [pc-4]\n"));
   EXPECT_GE(a.sections()[0].data().size(), 2);
}

// =============================================================================
// Number formats
// =============================================================================

TEST_F(AssemblerTest, number_hex_dollar_prefix)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte $AB\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0xAB);
}

TEST_F(AssemblerTest, number_hex_0x_prefix)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte 0xCD\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0xCD);
}

TEST_F(AssemblerTest, number_binary_percent_prefix)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte %11110000\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0xF0);
}

TEST_F(AssemblerTest, number_binary_0b_prefix)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte 0b00001111\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x0F);
}

TEST_F(AssemblerTest, number_decimal)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte 200\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 200);
}

TEST_F(AssemblerTest, number_negative_decimal)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\n.byte -10\n"));
   EXPECT_EQ(a.sections()[0].data()[0], (uint8_t)-10);
}

// =============================================================================
// Error handling
// =============================================================================

TEST_F(AssemblerTest, error_no_origin_set)
{
   auto a = createAssembler();
   EXPECT_FALSE(a.assemble("nop\n"));
   EXPECT_TRUE(a.errormsg().find("no origin") != std::string::npos);
}

TEST_F(AssemblerTest, error_unknown_instruction)
{
   auto a = createAssembler();
   EXPECT_FALSE(a.assemble(".org $0000\nxyz\n"));
   EXPECT_TRUE(a.errormsg().find("unrecognized") != std::string::npos);
}

TEST_F(AssemblerTest, error_undefined_identifier)
{
   auto a = createAssembler();
   EXPECT_FALSE(a.assemble(".org $0000\n.word undefined_label\n"));
   EXPECT_TRUE(a.errormsg().find("not defined") != std::string::npos);
}

TEST_F(AssemblerTest, error_duplicate_label)
{
   auto a = createAssembler();
   EXPECT_FALSE(a.assemble(".org $0000\nlabel:\nlabel:\n"));
   EXPECT_TRUE(a.errormsg().find("already defined") != std::string::npos);
}

// =============================================================================
// Complex programs
// =============================================================================

TEST_F(AssemblerTest, program_with_multiple_sections)
{
   auto a = createAssembler();
   std::string program = R"(
      .org $0000
      nop
      nop

      .org $1000
      nop
   )";
   EXPECT_TRUE(a.assemble(program));
   EXPECT_EQ(a.sections().size(), 2);
   EXPECT_EQ(a.sections()[0].offset(), 0x0000);
   EXPECT_EQ(a.sections()[1].offset(), 0x1000);
}

TEST_F(AssemblerTest, program_with_labels_and_jumps)
{
   auto a = createAssembler();
   std::string program = R"(
      .org $1000
   start:
      nop
      jmp start
   )";
   EXPECT_TRUE(a.assemble(program));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 4);
}

TEST_F(AssemblerTest, program_with_data_and_code)
{
   auto a = createAssembler();
   std::string program = R"(
      .org $0000
      .byte $01, $02, $03

      .org $1000
      nop
   )";
   EXPECT_TRUE(a.assemble(program));
   EXPECT_EQ(a.sections().size(), 2);
   EXPECT_EQ(a.sections()[0].data(), std::vector<uint8_t>({0x01, 0x02, 0x03}));
}

TEST_F(AssemblerTest, program_with_constants)
{
   auto a = createAssembler();
   std::string program = R"(
      SCREEN = $4000
      COLOR = $FF

      .org $0000
      mov a, #COLOR
      mov x, #SCREEN
   )";
   EXPECT_TRUE(a.assemble(program));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[1], 0xFF);       // COLOR value
   EXPECT_EQ(data[3], 0x40);       // SCREEN high byte
   EXPECT_EQ(data[4], 0x00);       // SCREEN low byte
}

// =============================================================================
// Two-operand instructions
// =============================================================================

TEST_F(AssemblerTest, two_operand_instruction)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, #$42\n"));
   auto& data = a.sections()[0].data();
   EXPECT_GE(data.size(), 2);
}

TEST_F(AssemblerTest, pop_instructions)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\npop a\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x0C); // pop a opcode
}

TEST_F(AssemblerTest, pop_flags)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\npop f\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x0D); // pop f opcode
}

TEST_F(AssemblerTest, pop_all)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\npop all\n"));
   EXPECT_EQ(a.sections()[0].data()[0], 0x0E); // pop all opcode
}

// =============================================================================
// SP immediate
// =============================================================================

TEST_F(AssemblerTest, mov_sp_immediate)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov sp, #$FFFF\n"));
   auto& data = a.sections()[0].data();
   EXPECT_EQ(data[0], 0x05); // mov sp, #16 opcode
   EXPECT_EQ(data[1], 0xFF);
   EXPECT_EQ(data[2], 0xFF);
}

// =============================================================================
// Case sensitivity
// =============================================================================

TEST_F(AssemblerTest, mnemonic_case_insensitive)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nNOP\n"));
   EXPECT_TRUE(a.assemble(".org $0000\nnop\n"));
   EXPECT_TRUE(a.assemble(".org $0000\nNoP\n"));
}

TEST_F(AssemblerTest, register_case_insensitive)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".org $0000\nmov A, #$12\n"));
   EXPECT_TRUE(a.assemble(".org $0000\nmov a, #$12\n"));
}

TEST_F(AssemblerTest, directive_case_insensitive)
{
   auto a = createAssembler();
   EXPECT_TRUE(a.assemble(".ORG $0000\n.BYTE $12\n"));
   EXPECT_TRUE(a.assemble(".org $0000\n.byte $12\n"));
}
