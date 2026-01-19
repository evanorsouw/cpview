#ifndef _ASSEMBLER_H_
#define _ASSEMBLER_H_

#include <string>
#include <vector>
#include <map>

#include <tokenizer.h>
#include <ucodeparser.h>

namespace assembler
{

   class Assembler
   {
   private:
      class Section
      {
      private:
         uint64_t _offset;
         std::vector<uint8_t> _data;

      public:
         Section(uint64_t offset) { _offset = offset; }

         bool add(uint8_t b)
         {
            if (_offset + _data.size() >= 0x10000)
               return false;
            _data.push_back(b);
            return true;
         }

         /* @returns the offset where this section starts */
         uint64_t offset() const { return _offset; }

         /* @returns the data placed at offset */
         const std::vector<uint8_t>& data() const { return _data; }

         /* @returns the next free addres in this section */
         uint64_t address() const { return _offset + _data.size(); }
      };

      struct operand
      {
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
      bool parseStringDirective();
      bool parseInstruction(const std::string& mnemonic);
      bool parseAssignment(const std::string& identifier);
      bool parseOperand(operand& op);
      bool addOperandBytes(const std::string& type, const operand& parsed);
      bool parseExpression(int64_t& value);
      bool parsePrimaryExpression(int64_t& value);
      bool parseFunctionCall(int64_t& value);
      bool parseArguments(std::vector<int64_t> args);
      bool parseAddressExpression(int64_t& value);
      bool parsePrimaryAddress(int64_t& value);
      bool parseIdentifier(int64_t& value);
      bool parseNumber(int64_t& value);

      void addSection(uint64_t offset);
      bool currentAddress(int64_t& address);
      bool addByte(uint8_t b);
      bool addWord(uint16_t w);
      bool addIdentifier(const std::string& id, int64_t value);
      bool getIdentifier(const std::string& id, int64_t& value);
      bool inRange(int64_t v, int64_t min, int64_t max) { return v >= min && v <= max; }
      bool isMatchingOperand(const std::string& expected, const std::string& actual);
   };

}

#endif

