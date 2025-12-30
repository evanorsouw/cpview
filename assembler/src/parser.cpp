
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

#include "parser.h"

using namespace assembler;

Parser::Parser(std::string assembly)
{
    _tok = std::make_shared<Tokenizer>(assembly);
    _tok->eolIsToken(true);
}

bool Parser::parse()
{
    do
    {
        if (!parseLine())
            return false;
    } 
    while (!_tok->isEof());

    return true;
}

bool Parser::error(std::string msg)
{
    std::cerr << "@" << _tok->lineno() << ":" << _tok->column() << ": " << msg << "\n";
    return false;
}

bool Parser::parseEOL()
{
    if (!_tok->match("\n") && !_tok->isEof())
        return error("expected eol-of-line");
    return true;
}

bool Parser::parseLine()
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

bool Parser::parseLabel()
{
    auto pos = _tok->save();
    std::string identifier;
    if (_tok->identifier(identifier))
    {
        if (_tok->match(":"))
        {
            // !!! store label
            return true;
        }
    }
    _tok->restore(pos);
    return true;
}

bool Parser::parseStatement()
{
    _tok->skipWhites();

    if (_tok->head() == '.')
        return parseDirective();

    return parseInstruction();
}

bool Parser::parseDirective()
{
    if (_tok->match(".org"))
        return parseOrgDirective();
    if (_tok->match(".byte"))
        return parseByteDirective();
    if (_tok->match(".word"))
        return parseWordDirective();
    if (_tok->match(".equ"))
        return parseWordDirective();
    if (_tok->match(".string"))
        return parseWordDirective();

    return error("syntax error, unrecognized directive");
}

bool Parser::parseOrgDirective()
{
    int64_t value;
    if (!parseExpression(value))
        return false;
    return true;
}

bool Parser::parseByteDirective()
{
    return true;
}

bool Parser::parseWordDirective()
{
    return true;
}

bool Parser::parseEquDirective()
{
    return true;
}

bool Parser::parseStringDirective()
{
    return true;
}

bool Parser::parseInstruction()
{
    Operand op1, op2;

    if (_tok->match("mov"))
    {
        if (!parseOperand(op1))
            return false;

        if (!_tok->match(','))
            return error("syntax error: ',' expected between operands");

        if (!parseOperand(op2))
            return false;

        return true;
    }
    if (_tok->match("jmp"))
    {
        if (!parseOperand(op1))
            return false;
        return true;
    }
    if (_tok->match("nop"))
        return true;

return error("unrecognized instruction");
}

bool Parser::parseOperand(Operand& op)
{
    int64_t value;

    if (_tok->match('#'))
    {
        if (!parseExpression(value))
            return false;
        op = Operand(OperandType::Immediate);
        return true;
    }
    if (_tok->match("x") || _tok->match("X"))
    {
        op = Operand(OperandType::Register);
        return true;
    }
    if (_tok->match("y") || _tok->match("Y"))
    {
        op = Operand(OperandType::Register);
        return true;
    }
    if (_tok->match("a") || _tok->match("A"))
    {
        op = Operand(OperandType::Register);
        return true;
    }
    if (_tok->match('['))
    {
        if (!parseAddressExpression(value))
            return false;

        auto reg1 = OffsetRegister::None;
        auto reg2 = OffsetRegister::None;
        if (!parseRegOffset(reg1))
            return false;

        if (!_tok->match(']'))
            return error("expected ']'");

        if (reg1 == OffsetRegister::None)
        {
            if (!parseRegOffset(reg2))
                return false;
        }

        if (reg1 == OffsetRegister::None && reg1 == reg2)
        {
            op = Operand(OperandType::Indirect);
        }
        else if (reg1 != OffsetRegister::None)
        {
            op = Operand(OperandType::IndexedIndirect);
        }
        else
        {
            op = Operand(OperandType::IndirectIndexed);
        }
        return true;
    }

    if (!parseAddressExpression(value))
        return false;

    auto reg = OffsetRegister::None;
    if (!parseRegOffset(reg))
        return false;

    if (reg == OffsetRegister::None)
    {
        op = Operand(OperandType::Direct);
    }
    else
    {
        op = Operand(OperandType::DirectIndexed);
    }
    return true;
}

bool Parser::parseExpression(int64_t& value)
{
    if (!parsePrimaryExpression(value))
        return false;
    return true;
}

bool Parser::parsePrimaryExpression(int64_t& value)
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

bool Parser::parseFunctionCall(int64_t& value)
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

bool Parser::parseArguments(std::vector<int64_t> args)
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

bool Parser::parseAddressExpression(int64_t& value)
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

bool Parser::parsePrimaryAddress(int64_t& value)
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

bool Parser::parseIdentifier(int64_t& value)
{
    std::string identifier;
    if (!_tok->identifier(identifier))
        error("identifier expected");

    // !!! get value from identifier
    value = 0;
    return true;
}

bool Parser::parseNumber(int64_t &value)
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

bool Parser::parseRegOffset(OffsetRegister& regoff)
{
    regoff = OffsetRegister::None;
    if (_tok->match("+"))
    {
        if (_tok->match("x") || _tok->match("X"))
        {
            regoff = OffsetRegister::X;
        }
        else if (_tok->match("y") || _tok->match("Y"))
        {
            regoff = OffsetRegister::Y;
        }
        else
            return error("expected 'X' or 'Y' after +");
    }
    return true;
}