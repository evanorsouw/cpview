
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <vector>

#include <ucodeparser.h>
#include "assembler.h"
#include "stringtool.h"

using namespace assembler;
using namespace cpview;

Assembler::Assembler(std::string ucode)
{
   _ucodespec = ucode;
}

bool Assembler::assemble(std::string assembly)
{
   cpview::UCodeParser parser;
   if (!parser.parse(_ucodespec))
      return error("failed to parse ucode: " + parser.errormsg());

   _instructions = parser.instructions();
   _identifiers.clear();

   for (_pass = 1; _pass < 3; ++_pass)
   {
      _sections.clear();
      _tok = std::make_shared<shared::Tokenizer>(assembly);
      _tok->eolIsToken(true);
      _tok->ignorecase(true);
      _tok->linecomment(";");

      do
      {
         if (!parseLine())
            return false;
      } while (!_tok->isEof());
   }
   return true;
}

uint64_t assembler::Assembler::disassemble(const Section& section, uint64_t address, std::ostream& dst)
{
   auto relpc = address - section.offset();
   auto opcode = section.data()[relpc];
   auto it = std::find_if(_instructions.begin(), _instructions.end(), [&](const instruction& ins) {
      return ins.opcode == opcode;
      });
   dst << std::hex << std::uppercase << std::setfill('0');
   dst << std::setw(4) << address << " ";
   if (it == _instructions.end())
   {
      dst << "...";
      return address + 1;
   }
   dst << shared::toupper(it->mnemonic);

   auto o1 = section.data()[relpc + 1];
   auto o2 = section.data()[relpc + 2];
   if (!it->operand1.empty())
   {
      dst << " ";
      disassemble(it->operand1, o1, o2, address + 1, dst);
   }
   if (!it->operand2.empty())
   {
      dst << ", ";
      disassemble(it->operand2, o1, o2, address + 1, dst);
   }
   return address;
}

void Assembler::disassemble(const std::string& operand, uint8_t o1, uint8_t o2, uint64_t pc, std::ostream& dst)
{
   std::vector<std::string> fixedmappings = { "x","[x]","[-x]","[x+]","y","[y]","[-y]","[y+]","a","f","sp","all" };
   auto it = std::find_if(fixedmappings.begin(), fixedmappings.end(), [&](const std::string& s) {
      return shared::iequals(s, operand);
      });
   if (it != fixedmappings.end())
   {
      dst << shared::toupper(operand);
      return;
   }

   if (operand == "#8")
   {
      dst << "#$" << std::setw(2) << (uint32_t)o1;
      return;
   }
   if (operand == "#16")
   {
      dst << "#$" << std::setw(2) << (uint32_t)o1 << std::setw(2) << (uint32_t)o2;
      return;
   }
   if (shared::iequals(operand, "16"))
   {
      dst << "$" << std::setw(2) << (uint32_t)o1 << std::setw(2) << (uint32_t)o2;
      return;
   }
   if (shared::iequals(operand, "[16]"))
   {
      dst << "[$" << std::setw(2) << (uint32_t)o1 << std::setw(2) << (uint32_t)o2 << "]";
      return;
   }
   if (shared::iequals(operand, "[16+X]"))
   {
      dst << "[$" << std::setw(2) << (uint32_t)o1 << std::setw(2) << (uint32_t)o2 << "+X]";
      return;
   }
   if (shared::iequals(operand, "[16+Y]"))
   {
      dst << "[$" << std::setw(2) << (uint32_t)o1 << std::setw(2) << (uint32_t)o2 << "+Y]";
      return;
   }
   if (shared::iequals(operand, "pcrel"))
   {
      auto address = pc + (int8_t)o1 + 1;
      dst << "$" << std::setw(4) << address;
      return;
   }
   if (shared::iequals(operand, "[pc+8]"))
   {
      auto offset = (int8_t)o1;
      dst << "[PC" << (offset >= 0 ? "+" : "") << std::dec << (int)offset << "]";
      return;
   }
   if (shared::iequals(operand, "[sp+8]"))
   {
      dst << "[SP+" << std::dec << (int32_t)o1 << "]";
      return;
   }
   if (shared::iequals(operand, "16+x"))
   {
      dst << "$" << std::setw(2) << (uint32_t)o1 << std::setw(2) << (uint32_t)o2 << "+X";
      return;
   }
   if (shared::iequals(operand, "16+y"))
   {
      dst << "$" << std::setw(2) << (uint32_t)o1 << std::setw(2) << (uint32_t)o2 << "+Y";
      return;
   }
}

bool Assembler::error(std::string msg)
{
   _errormsg = "@" + std::to_string(_tok->lineno()) + ":" + std::to_string(_tok->column()) + ": " + msg;
   return false;
}

bool Assembler::parseEOL()
{
   if (!_tok->match("\n") && !_tok->isEof())
   {
      std::string next;
      while (!std::isspace(_tok->head()))
      {
         next += _tok->next();
      }
      return error("unexpected characters: '" + next + "', expected eol-of-line");
   }
   return true;
}

bool Assembler::parseLine()
{
   if (!_tok->trymatch("\n"))
   {
      if (!parseLabel())
         return false;

      if (_tok->match("\n") || _tok->isEof())
         return true;

      if (!parseStatement())
         return false;
   }
   return parseEOL();
}

bool Assembler::parseLabel()
{
   auto pos = _tok->save();
   std::string identifier;
   if (_tok->identifier(identifier))
   {
      if (_tok->match(":"))
      {
         int64_t address;
         if (!currentAddress(address))
            return false;
         if (!addIdentifier(identifier, address))
            return false;
         return true;
      }
   }
   _tok->restore(pos);
   return true;
}

bool Assembler::parseStatement()
{
   _tok->skipWhites();

   if (_tok->head() == '.')
      return parseDirective();

   // check instruction or assignment
   std::string identifier;
   if (!_tok->identifier(identifier))
      return error("'mnemonic' or 'assignment' expected");

   if (_tok->match("="))
      return parseAssignment(identifier);

   return parseInstruction(identifier);
}

bool Assembler::parseDirective()
{
   if (_tok->match(".org"))
      return parseOrgDirective();
   if (_tok->match(".byte"))
      return parseByteDirective();
   if (_tok->match(".word"))
      return parseWordDirective();
   if (_tok->match(".dword"))
      return parseDwordDirective();
   if (_tok->match(".string"))
      return parseStringDirective();

   return error("syntax error, unrecognized directive");
}

bool Assembler::parseOrgDirective()
{
   int64_t value;
   if (!parseExpression(value))
      return false;

   if (_pass == 2 && !inRange(value, 0, 0xFFFF))
      return error("origin='" + std::to_string(value) + "' must be in range [0x0000, 0xFFFF]");

   addSection(value);

   return true;
}

bool Assembler::parseByteDirective()
{
   int64_t value;
   do
   {
      if (!parseExpression(value))
         return false;

      if (_pass == 2)
      {
         if (!inRange(value, -128, 255))
            return error("byte value='" + std::to_string(value) + "' is out of 8 bit range");

         if (!addByte((uint8_t)value))
            return false;
      }
   } while (_tok->match(","));

   return true;
}

bool Assembler::parseWordDirective()
{
   int64_t value;
   do
   {
      if (!parseExpression(value))
         return false;

      if (_pass == 2)
      {
         if (!inRange(value, -32768, 65535))
            return error("word value='" + std::to_string(value) + "' is out of 16 bit range");

         if (!addWord((uint16_t)value))
            return false;
      }
   } while (_tok->match(","));

   return true;
}

bool Assembler::parseDwordDirective()
{
   int64_t value;
   do
   {
      if (!parseExpression(value))
         return false;

      if (_pass == 2)
      {
         if (!inRange(value, -2147483648, 4294967295))
            return error("word value='" + std::to_string(value) + "' is out of 32 bit range");

         if (!addDword((uint32_t)value))
            return false;
      }
   } while (_tok->match(","));

   return true;
}

bool Assembler::parseStringDirective()
{
   return true;
}

bool Assembler::parseAssignment(const std::string& identifier)
{
   int64_t value;
   if (!parseExpression(value))
      return false;

   return addIdentifier(identifier, value);
}

bool Assembler::parseInstruction(const std::string& mnemonic)
{
   std::vector<operand> operands;
   auto operandsok = true;
   if (!_tok->trymatch("\n") && !_tok->isEof())
   {
      do
      {
         operand op;
         if (!parseOperand(op))
         {
            operandsok = false;
            break;
         }
         operands.push_back(op);
      } while (_tok->match(","));
   }

   auto mnemonic_found = false;
   auto it = std::find_if(_instructions.begin(), _instructions.end(), [&](const instruction& ins) {
      auto mnemonic_ok = shared::iequals(ins.mnemonic, mnemonic);
      mnemonic_found |= mnemonic_ok;
      auto op1_ok = isMatchingOperand(ins.operand1, (operands.size() > 0 ? operands[0].type : ""));
      auto op2_ok = isMatchingOperand(ins.operand2, (operands.size() > 1 ? operands[1].type : ""));
      return mnemonic_ok && op1_ok && op2_ok;
      });

   if (it == _instructions.end())
   {
      if (!mnemonic_found)
         return error("unrecognized instruction='" + mnemonic + "'");
      if (operandsok)
      {
         std::string operandsmsg;
         for(auto &op : operands)
         { 
            if (!operandsmsg.empty())
               operandsmsg += ",";
            operandsmsg += op.raw;
         }
         return error("operands '" + operandsmsg + "' not valid for this instruction");
      }
      return error("unable to parse operands for instruction='" + mnemonic + "': " + _errormsg);
   }

   auto& ins = *it;

   if (!addByte(ins.opcode))
      return false;

   if (!ins.operand1.empty())
   {
      if (!addOperandBytes(ins.operand1, operands[0]))
         return false;
   }
   if (!ins.operand2.empty())
   {
      if (!addOperandBytes(ins.operand2, operands[1]))
         return false;
   }

   return true;
}

bool Assembler::parseOperand(operand& op)
{
   _tok->skipWhites();
   auto start = _tok->save();
   if (!parseOperandWithoutRaw(op))
      return false;

   auto restore = _tok->save();
   _tok->restore(start);
   op.raw = "";
   while (_tok->save() < restore)
   {
      op.raw += _tok->next();
   }
   return true;
}

bool Assembler::parseOperandWithoutRaw(operand& op)
{
   int64_t value;

   if (_tok->match("#"))
   {
      if (!parseExpression(value))
         return false;

      if (inRange(value, -128, 255))
      {
         op.type = "#8";
         op.value = (uint8_t)value;
      }
      else if (inRange(value, -32768, 65535))
      {
         op.type = "#16";
         op.value = (uint16_t)value;
      }
      else
      {
         return error("value='" + std::to_string(value) + "' out of range [0x0000,0xFFFF]");
      }
      return true;
   }
   if (_tok->match("SP"))
   {
      op.type = "SP";
      op.value = 0;
      return true;
   }
   if (_tok->match("X"))
   {
      op.type = "X";
      return true;
   }
   if (_tok->match("Y"))
   {
      op.type = "Y";
      return true;
   }
   if (_tok->match("ALL"))
   {
      op.type = "ALL";
      return true;
   }
   if (_tok->match("A"))
   {
      op.type = "A";
      return true;
   }
   if (_tok->match("F"))
   {
      op.type = "F";
      return true;
   }
   if (_tok->match('['))
   {
      if (_tok->trymatch("X") || _tok->trymatch("Y"))
      {
         if (_tok->match("X"))
         {
            op.type = _tok->match("+") ? "[X+]" : "[X]";
         }
         else if (_tok->match("Y"))
         {
            op.type = _tok->match("+") ? "[Y+]" : "[Y]";
         }
         if (!_tok->match("]"))
            return error("']' expected");
         return true;
      }
      while (_tok->match("-"))
      {
         auto pos = _tok->save();
         if (_tok->match("X"))
         {
            op.type = "[-X]";
         }
         else if (_tok->match("Y"))
         {
            op.type = "[-Y]";
         }
         else
            break;
         if (!_tok->match("]"))
            return error("']' expected");
         return true;
      }
      if (_tok->trymatch("SP") || _tok->trymatch("PC"))
      {
         std::string regname;
         _tok->identifier(regname);
         regname = shared::toupper(regname);

         auto negate = false;
         if (!_tok->match("+"))
         {
            if (!_tok->match("-"))
               return error("'+' or '-' expected after " + regname);
            negate = true;
         }
         int64_t offset;
         if (!parseExpression(offset))
            return false;
         if (negate)
            offset = -offset;

         if (regname == "SP")
         {
            if (!inRange(offset, 0, 255))
               return error("offset='" + std::to_string(offset) + "' out of range [0,255]");
            op.type = "[SP+8]";
         }
         else
         {
            if (!inRange(offset, -128, 127))
               return error("offset='" + std::to_string(offset) + "' out of range [-128,127]");
            op.type = "[PC+8]";
         }
         op.value = (uint16_t)offset;

         if (!_tok->match("]"))
            return error("']' expected");
         return true;
      }
      if (!parseAddressExpression(value))
         return false;

      if (!inRange(value, -32768, 65535))
         return error("address='" + std::to_string(value) + "' out of range [0x0000,0xFFFF]");

      op.value = (uint16_t)value;

      if (_tok->match("+"))
      {
         if (_tok->match("X"))
         {
            op.type = "[16+X]";
         }
         else if (_tok->match("Y"))
         {
            op.type = "[16+Y]";
         }
      }
      else
      {
         op.type = "[16]";
         op.value = (uint16_t)value;
      }

      if (!_tok->match(']'))
         return error("expected ']'");

      return true;
   }

   if (!parseAddressExpression(value))
      return false;

   if (!inRange(value, -32768, 65535))
      return error("address='" + std::to_string(value) + "' out of range [0x0000,0xFFFF]");

   op.type = "16";
   op.value = (uint16_t)value;

   if (_tok->match("+"))
   {
      if (_tok->match("X"))
      {
         op.type = "16+X";
         return true;
      }
      if (_tok->match("Y"))
      {
         op.type = "16+Y";
         return true;
      }
      return error("+X or +Y expected");
   }

   return true;
}

bool Assembler::addOperandBytes(const std::string& type, const operand& parsed)
{
   if (shared::iequals(type, "[pc+8]"))
   {
      int64_t pc;
      currentAddress(pc);
      auto offset = (int16_t)parsed.value;
      if (_pass == 2 && (offset > 127 || offset < -128))
         return error("offset exceed 1 byte range [-128,127]");
      return addByte((uint8_t)offset);
   }
   if (shared::iequals(type, "[sp+8]"))
      return addByte((uint8_t)parsed.value);
   if (shared::iequals(type, "pcrel"))
   {
      int64_t pc;
      currentAddress(pc);
      auto offset = parsed.value - (pc + 1);
      if (_pass == 2 && (offset > 127 || offset < -128))
         return error("offset exceed 1 byte range [-128,127]");
      return addByte((uint8_t)offset);
   }
   if (type.find("8") != std::string::npos)
      return addByte((uint8_t)parsed.value);
   if (type.find("16") != std::string::npos)
      return addWord((uint16_t)parsed.value);
   return true;
}

bool Assembler::parseAddressExpression(int64_t& value)
{
   if (!parsePrimaryAddress(value))
      return false;

   if (_tok->trymatch("+") || _tok->trymatch("-"))
   {
      auto pos = _tok->save();
      bool negate = !_tok->match("+") || _tok->match("-");
      int64_t offset;
      if (!parsePrimaryAddress(offset))
      {
         // failed, assume it is +X or +Y
         _tok->restore(pos);
         return true;
      }
      value += negate ? (-offset) : offset;
   }
   return true;
}

bool Assembler::parsePrimaryExpression(int64_t& value)
{
   if (_tok->match("("))
   {
      if (!parseExpression(value))
         return false;
      if (!_tok->match(")"))
         return error("missing ')'");
      return true;
   }

   if (parseNonXYIdentifier(value))
      return true;

   return parseNumber(value);
}

bool Assembler::parseExpression(int64_t& value)
{
   if (!parseLogicalOrExpression(value))
      return error("expression expected: " + _errormsg);

   return true;
}

bool Assembler::parseLogicalOrExpression(int64_t& value)
{
   if (!parseLogicalAndExpression(value))
      return false;

   while (_tok->match("||"))
   {
      int64_t rhs;
      if (!parseLogicalAndExpression(rhs))
         return false;
      value = (value || rhs) ? 1 : 0;
   }
   return true;
}

bool Assembler::parseLogicalAndExpression(int64_t& value)
{
   if (!parseBitwiseOrExpression(value))
      return false;

   while (_tok->match("&&"))
   {
      int64_t rhs;
      if (!parseBitwiseOrExpression(rhs))
         return false;
      value = (value && rhs) ? 1 : 0;
   }
   return true;
}

bool Assembler::parseBitwiseOrExpression(int64_t& value)
{
   if (!parseBitwiseXorExpression(value))
      return false;

   while (_tok->match("|"))
   {
      int64_t rhs;
      if (!parseBitwiseXorExpression(rhs))
         return false;
      value |= rhs;
   }
   return true;
}

bool Assembler::parseBitwiseXorExpression(int64_t& value)
{
   if (!parseBitwiseAndExpression(value))
      return false;

   while (_tok->match("^"))
   {
      int64_t rhs;
      if (!parseBitwiseAndExpression(rhs))
         return false;
      value ^= rhs;
   }
   return true;
}

bool Assembler::parseBitwiseAndExpression(int64_t& value)
{
   if (!parseEqualityExpression(value))
      return false;

   while (_tok->match("&"))
   {
      int64_t rhs;
      if (!parseEqualityExpression(rhs))
         return false;
      value &= rhs;
   }
   return true;
}

bool Assembler::parseEqualityExpression(int64_t& value)
{
   if (!parseRelationalExpression(value))
      return false;

   while (true)
   {
      if (_tok->match("=="))
      {
         int64_t rhs;
         if (!parseRelationalExpression(rhs))
            return false;
         value = value == rhs ? 1 : 0;
      }
      else if (_tok->match("!="))
      {
         int64_t rhs;
         if (!parseRelationalExpression(rhs))
            return false;
         value = value != rhs ? 1 : 0;
      }
      else
         break;
   }
   return true;
}

bool Assembler::parseRelationalExpression(int64_t& value)
{
   if (!parseShiftExpression(value))
      return false;

   while (true)
   {
      if (_tok->match("<="))
      {
         int64_t rhs;
         if (!parseShiftExpression(rhs))
            return false;
         value = value <= rhs ? 1 : 0;
      }
      else if (_tok->match(">="))
      {
         int64_t rhs;
         if (!parseShiftExpression(rhs))
            return false;
         value = value >= rhs ? 1 : 0;
      }
      else if (_tok->match("<"))
      {
         int64_t rhs;
         if (!parseShiftExpression(rhs))
            return false;
         value = value < rhs ? 1 : 0;
      }
      else if (_tok->match(">"))
      {
         int64_t rhs;
         if (!parseShiftExpression(rhs))
            return false;
         value = value > rhs ? 1 : 0;
      }
      else
         break;
   }
   return true;
}

bool Assembler::parseShiftExpression(int64_t& value)
{
   if (!parseAdditiveExpression(value))
      return false;

   while (true)
   {
      if (_tok->match("<<"))
      {
         int64_t rhs;
         if (!parseAdditiveExpression(rhs))
            return false;
         value <<= rhs;
      }
      else if (_tok->match(">>"))
      {
         int64_t rhs;
         if (!parseAdditiveExpression(rhs))
            return false;
         value >>= rhs;
      }
      else
         break;
   }
   return true;
}

bool Assembler::parseAdditiveExpression(int64_t& value)
{
   if (!parseMultiplicativeExpression(value))
      return false;

   while (true)
   {
      if (_tok->match("+"))
      {
         int64_t rhs;
         if (!parseMultiplicativeExpression(rhs))
            return false;
         value += rhs;
      }
      else if (_tok->match("-"))
      {
         int64_t rhs;
         if (!parseMultiplicativeExpression(rhs))
            return false;
         value -= rhs;
      }
      else
         break;
   }
   return true;
}

bool Assembler::parseMultiplicativeExpression(int64_t& value)
{
   if (!parseUnaryExpression(value))
      return false;

   while (true)
   {
      if (_tok->match("*"))
      {
         int64_t rhs;
         if (!parseUnaryExpression(rhs))
            return false;
         value *= rhs;
      }
      else if (_tok->match("/"))
      {
         int64_t rhs;
         if (!parseUnaryExpression(rhs))
            return false;
         if (rhs == 0)
            return error("division by zero");
         value /= rhs;
      }
      else if (_tok->match("%"))
      {
         int64_t rhs;
         if (!parseUnaryExpression(rhs))
            return false;
         if (rhs == 0)
            return error("modulo by zero");
         value %= rhs;
      }
      else
         break;
   }
   return true;
}

bool Assembler::parseUnaryExpression(int64_t& value)
{
   if (_tok->match("-"))
   {
      if (!parseUnaryExpression(value))
         return false;
      value = -value;
      return true;
   }
   if (_tok->match("+"))
   {
      return parseUnaryExpression(value);
   }
   if (_tok->match("~"))
   {
      if (!parseUnaryExpression(value))
         return false;
      value = ~value;
      return true;
   }
   if (_tok->match("!"))
   {
      if (!parseUnaryExpression(value))
         return false;
      value = !value;
      return true;
   }
   return parsePrimaryExpression(value);
}

bool Assembler::parseFunctionCall(int64_t& value)
{
   std::string functionname;
   if (!_tok->identifier(functionname))
      return false;

   if (!_tok->match("("))
      return error("syntax error");

   std::vector<int64_t> args;
   parseArguments(args);

   if (!_tok->match(")"))
      return error("')' expected");

   throw std::runtime_error("function calls not yet supported");

   return true;
}

bool Assembler::parseArguments(std::vector<int64_t> args)
{
   if (_tok->trymatch(")"))
      return true;

   int64_t arg;
   do
   {
      if (!parseExpression(arg))
         return false;
      args.push_back(arg);
   } while (_tok->match(","));

   return true;
}

bool Assembler::parsePrimaryAddress(int64_t& value)
{
   if (_tok->match("("))
   {
      if (!parseExpression(value))
         return false;
      if (!_tok->match(")"))
         return error("')' expected");
      return true;
   }

   if (parseNonXYIdentifier(value))
      return true;

   if (!parseNumber(value))
      return error("expression: expected number, identifier or (expression))");
   return true;
}

bool Assembler::parseNonXYIdentifier(int64_t& value)
{
   std::string id;
   if (!_tok->tryidentifier(id))
      return false;

   if (shared::iequals(id, "x") || shared::iequals(id, "y"))
      return false;

   return parseIdentifier(value);
}

bool Assembler::parseIdentifier(int64_t& value)
{
   std::string identifier;
   if (!_tok->identifier(identifier))
      error("identifier expected");

   if (_pass == 2)
      return getIdentifier(identifier, value);

   // during pass 1, retrieve value best-effort. 
   if (!getIdentifier(identifier, value))
      value = 0;

   return true;
}

bool Assembler::parseNumber(int64_t& value)
{
   if (_tok->match("0x") || _tok->match("$"))
      return _tok->integer(value, 16, false);

   if (_tok->match("%") || _tok->match("0b"))
      return _tok->integer(value, 2, false);

   auto negative = _tok->match("-");
   if (!_tok->integer(value, 10, false))
      return false;

   value = negative ? -value : value;
   return true;
}

void Assembler::addSection(uint64_t offset)
{
   auto it = std::find_if(_sections.begin(), _sections.end(), [offset](const Section& s) {
      return s.offset() == offset;
      });
   _sections.push_back(offset);
}

bool Assembler::currentAddress(int64_t& address)
{
   if (_sections.empty())
      return error("no origin set, use .org to define an origin first");
   address = _sections.back().address();
   return true;
}

bool Assembler::addByte(uint8_t b)
{
   if (_sections.empty())
      return error("no origin set, use .org to define an origin first");

   auto& s = _sections.back();
   if (!s.add(b))
      return error("section overflow beyond 0xFFFF");

   return true;
}

bool Assembler::addWord(uint16_t w)
{
   return addByte((uint8_t)(w >> 8)) && addByte((uint8_t)w);
}

bool Assembler::addDword(uint32_t w)
{
   return 
      addByte((uint8_t)(w >> 24)) && 
      addByte((uint8_t)(w >> 16)) && 
      addByte((uint8_t)(w >> 8)) && 
      addByte((uint8_t)w);
}

bool Assembler::addIdentifier(const std::string& id, int64_t value)
{
   if (_pass == 2)
      return true;

   auto uniform_id = shared::tolower(id);
   if (_identifiers.contains(uniform_id))
      return error("identifier='" + id + "' is already defined");

   _identifiers[uniform_id] = value;
   return true;
}

bool Assembler::getIdentifier(const std::string& id, int64_t& value)
{
   auto uniform_id = shared::tolower(id);
   if (!_identifiers.contains(uniform_id))
      return error("identifier='" + id + "' is not defined");

   value = _identifiers[uniform_id];
   return true;
}

bool Assembler::isMatchingOperand(const std::string& expected, const std::string& actual)
{
   if (shared::iequals(actual, expected))
      return true;
   if (expected == "#16" && actual == "#8")
      return true;
   if (expected == "pcrel" && (actual == "8" || actual == "16"))
      return true;

   return false;
}