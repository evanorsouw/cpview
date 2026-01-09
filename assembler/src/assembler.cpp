
#include <algorithm>
#include <fstream>
#include <sstream>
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
    _sections.clear();
    _tok = std::make_shared<shared::Tokenizer>(assembly);
    _tok->eolIsToken(true);
    _tok->ignorecase(true);

    do
    {
        if (!parseLine())
            return false;
    } 
    while (!_tok->isEof());

    return true;
}

bool Assembler::error(std::string msg)
{
    _errormsg = "@" + std::to_string(_tok->lineno()) + ":" + std::to_string(_tok->column()) + ": " + msg;
    return false;
}

bool Assembler::parseEOL()
{
    if (!_tok->match("\n") && !_tok->isEof())
        return error("expected eol-of-line");
    return true;
}

bool Assembler::parseLine()
{
    if (!_tok->trymatch("\n"))
    {
        if (!parseLabel())
            return false;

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
            addIdentifier(identifier, address);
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
    if (_tok->match(".string"))
        return parseStringDirective();

    return error("syntax error, unrecognized directive");
}

bool Assembler::parseOrgDirective()
{
    int64_t value;
    if (!parseExpression(value))
        return false;

    if (!inRange(value, 0, 0xFFFF))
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

        if (!inRange(value, -128, 255))
            return error("byte value='" + std::to_string(value) + "' is out of 8 bit range");

        if (!addByte((uint8_t)value))
            return false;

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

        if (!inRange(value, -32768, 65535))
            return error("word value='" + std::to_string(value) + "' is out of 16 bit range");

        if (!addWord((uint16_t)value))
            return false;

    } while (_tok->match(","));

    return true;
}

bool Assembler::parseStringDirective()
{
    return true;
}

bool Assembler::parseAssignment(const std::string &identifier)
{
    int64_t value;
    if (!parseExpression(value))
        return false;

    return addIdentifier(identifier, value);
}

bool Assembler::parseInstruction(const std::string &mnemonic)
{
    std::vector<operand> operands;
    if (!_tok->trymatch("\n") && !_tok->isEof())
    {
        do
        {
            operand op;
            if (!parseOperand(op))
                return false;
            operands.push_back(op);
        } while (_tok->match(","));
    }

    auto mnemonic_found = false;
    auto it = std::find_if(_instructions.begin(), _instructions.end(), [&](const instruction& ins) {
        mnemonic_found |= shared::iequals(ins.mnemonic, mnemonic);
        auto op1_ok = isMatchingOperand(ins.operand1, (operands.size() > 0 ? operands[0].type : ""));
        auto op2_ok = isMatchingOperand(ins.operand2, (operands.size() > 1 ? operands[1].type : ""));
        return mnemonic_found && op1_ok && op2_ok;
    });

    if (it == _instructions.end())
    {
        if (!mnemonic_found)
            return error("unrecognized instruction='" + mnemonic + "'");
        return error("operands not valid for this instruction");
    }

    auto& ins = *it;

    if (!addByte(ins.opcode))
        return false;

    if (!ins.operand1.empty())
    {
        addOperandBytes(ins.operand1, operands[0]);
    }
    if (!ins.operand2.empty())
    {
        addOperandBytes(ins.operand2, operands[1]);
    }

    return true;
}

bool Assembler::parseOperand(operand &op)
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
        if (!_tok->trymatch("+"))
        {
            op.type = "SP";
            return true;
        }
        int64_t value;
        if (!parseExpression(value))
            return false;

        if (!inRange(value, 0, 255))
            return error("offset='" + std::to_string(value) + "' out of range [0,255]");

        op.type = "SP+8";
        op.value = (uint16_t)value;
        return true;
    }
    if (_tok->match("PC"))
    {
        if (!_tok->trymatch("+"))
            return error("+<offset> expected after PC");

        int64_t value;
        if (!parseExpression(value))
            return false;

        if (inRange(value, -128, 127))
            return error("offset='" + std::to_string(value) + "' out of range [0,255]");

        op.type = "PC+8";
        op.value = (uint16_t)value;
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
        if (_tok->match("X+"))
        {
            op.type = "[X+]";
            return true;
        }
        if (_tok->match("Y+"))
        {
            op.type = "[Y+]";
            return true;
        }
        if (_tok->match("X"))
        {
            op.type = "[X]";
            return true;
        }
        if (_tok->match("Y"))
        {
            op.type = "[Y]";
            return true;
        }
        if (_tok->match("-X"))
        {
            op.type = "[-X]";
            return true;
        }
        if (_tok->match("-Y"))
        {
            op.type = "[-Y]";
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

bool Assembler::addOperandBytes(const std::string &type, const operand &parsed)
{
    if (type.find("8") != std::string::npos)
        return addByte((uint8_t)parsed.value);
    if (type.find("16") != std::string::npos)
        return addWord((uint16_t)parsed.value);
    return true;
}

bool Assembler::parseExpression(int64_t& value)
{
    if (!parsePrimaryExpression(value))
        return false;
    return true;
}

bool Assembler::parsePrimaryExpression(int64_t& value)
{
    if (_tok->match("("))
    {
        if (!parseExpression(value))
            return false;
        if (!_tok->match(")"))
            return error("')' expected");
        return true;
    }

    int pos = _tok->save();
    std::string identifier;
    if (!_tok->identifier(identifier))
        return parseNumber(value);
    auto functioncall = _tok->match("(");
    _tok->restore(pos);

    if (functioncall)
        return parseFunctionCall(value);

    return parseIdentifier(value);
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

bool Assembler::parseAddressExpression(int64_t& value)
{
    if (!parsePrimaryAddress(value))
        return false;

    if (_tok->trymatch("+") || _tok->trymatch("-"))
    {
        bool negate = _tok->trymatch("-");
        _tok->advance();
        int64_t offset;
        if (!parsePrimaryAddress(offset))
            return false;
        value += negate ? (-offset) : offset;
    }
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

    if (_tok->isidentifier(_tok->head(), true))
        return parseIdentifier(value);

    return parseNumber(value);
}

bool Assembler::parseIdentifier(int64_t& value)
{
    std::string identifier;
    if (!_tok->identifier(identifier))
        error("identifier expected");

    return getIdentifier(identifier, value);
}

bool Assembler::parseNumber(int64_t &value)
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

bool Assembler::addIdentifier(const std::string& id, int64_t value)
{
    auto uniform_id = shared::tolower(id);
    if (_identifiers.contains(id))
        return error("identifier='" + id + "' is already defined");

    _identifiers[uniform_id] = value;
    return true;
}

bool Assembler::getIdentifier(const std::string& id, int64_t &value)
{
    auto uniform_id = shared::tolower(id);
    if (!_identifiers.contains(id))
        return error("identifier='" + id + "' is not defined");

    value = _identifiers[id];
    return true;
}

bool Assembler::isMatchingOperand(const std::string& expected, const std::string& actual)
{
    if (shared::iequals(actual, expected))
        return true;
    if (expected == "#16" && actual == "#8")
        return true;
    return false;
}
