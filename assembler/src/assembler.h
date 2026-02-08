#ifndef _ASSEMBLER_H_
#define _ASSEMBLER_H_

#include <string>
#include <vector>
#include <map>

#include <section.h>
#include <tokenizer.h>
#include <ucodeparser.h>

namespace assembler
{

   class Assembler
   {
   public:
   private:
      struct operand
      {
         std::string raw;
         std::string type;
         uint16_t value = 0;
      };

   private:
      std::string _ucodespec;
      std::vector<cpview::instruction> _instructions;
      std::shared_ptr<shared::Tokenizer> _tok;
      std::map<std::string, uint64_t> _identifiers;
      std::vector<Section> _sections;
      std::string _errormsg;
      int _pass;

   public:
      Assembler(std::string ucode);

      /* @brief assemble a piece of assembly code into binary.
       * When succesful, the result is available as 1 or more sections().
       * In case of failure, the errormsg() returns the reason.
       * @returns true on success
       */
      bool assemble(std::string assembly);

      /* @brief disassemble an instruction
       * @param section the section that contains the data to disassemble
       * @param address the address to disassemble
       * @param dst disassemble to this stream
       * @return the address of the next instruction
       */
      uint64_t disassemble(const Section& section, uint64_t address, std::ostream &dst);

      const std::vector<Section>& sections() const { return _sections; }
      const std::string& errormsg() const { return _errormsg; }

   private:
      bool error(std::string msg);
      bool parseEOL();
      bool parseLine();
      bool parseLabel();
      bool parseStatement();
      bool parseDirective();
      bool parseOrgDirective();
      bool parseByteDirective();
      bool parseWordDirective();
      bool parseDwordDirective();
      bool parseStringDirective();
      bool parseInstruction(const std::string& mnemonic);
      bool parseAssignment(const std::string& identifier);
      bool parseOperand(operand& op);
      bool parseOperandWithoutRaw(operand& op);
      bool addOperandBytes(const std::string& type, const operand& parsed);
      bool parsePrimaryExpression(int64_t& value);
      bool parseUnaryExpression(int64_t& value);
      bool parseMultiplicativeExpression(int64_t& value);
      bool parseAdditiveExpression(int64_t& value);
      bool parseShiftExpression(int64_t& value);
      bool parseRelationalExpression(int64_t& value);
      bool parseEqualityExpression(int64_t& value);
      bool parseBitwiseAndExpression(int64_t& value);
      bool parseBitwiseXorExpression(int64_t& value);
      bool parseBitwiseOrExpression(int64_t& value);
      bool parseLogicalAndExpression(int64_t& value);
      bool parseLogicalOrExpression(int64_t& value);
      bool parseExpression(int64_t& value);
      bool parseFunctionCall(int64_t& value);
      bool parseArguments(std::vector<int64_t> args);
      bool parseAddressExpression(int64_t& value);
      bool parsePrimaryAddress(int64_t& value);
      bool parseNonXYIdentifier(int64_t& value);
      bool parseIdentifier(int64_t& value);
      bool parseNumber(int64_t& value);

      void addSection(uint64_t offset);
      bool currentAddress(int64_t& address);
      bool addByte(uint8_t b);
      bool addWord(uint16_t w);
      bool addDword(uint32_t w);
      bool addIdentifier(const std::string& id, int64_t value);
      bool getIdentifier(const std::string& id, int64_t& value);
      bool inRange(int64_t v, int64_t min, int64_t max) { return v >= min && v <= max; }
      bool isMatchingOperand(const std::string& expected, const std::string& actual);
      void disassemble(const std::string& operand, uint8_t hi, uint8_t lo, uint64_t pc, std::ostream& dst);
   };

}

#endif

