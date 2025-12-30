#ifndef _PARSER_H_
#define _PARSER_H_

#include <string>
#include <vector>

#include "operand.h"
#include "tokenizer.h"

namespace assembler
{

class Parser
{
private:
    std::shared_ptr<Tokenizer> _tok;

public:
    Parser(std::string file);

    bool parse();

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
    bool parseEquDirective();
    bool parseStringDirective();
    bool parseInstruction();
    bool parseOperand(Operand &op);
    bool parseExpression(int64_t &value);
    bool parsePrimaryExpression(int64_t& value);
    bool parseFunctionCall(int64_t& value);
    bool parseArguments(std::vector<int64_t> args);
    bool parseAddressExpression(int64_t &value);
    bool parsePrimaryAddress(int64_t& value);
    bool parseIdentifier(int64_t& value);
    bool parseNumber(int64_t& value);
    bool parseRegOffset(OffsetRegister& regoff);
};

}
#endif

