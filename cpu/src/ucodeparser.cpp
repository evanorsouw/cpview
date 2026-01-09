
#include <iostream>
#include <rapidjson/error/en.h>

#include <tokenizer.h>

#include "ucode.h"
#include "ucodeparser.h"

using namespace cpview;
using namespace rapidjson;

bool UCodeParser::parse(const std::string& ucode)
{
    rapidjson::Reader reader;
    rapidjson::StringStream ss(ucode.c_str());
    _csw = std::make_shared<rapidjson::CursorStreamWrapper<rapidjson::StringStream>>(ss);
    auto result = reader.Parse(*_csw, *this);
    switch (result.Code())
    {
    case kParseErrorNone:
        return true;

    case kParseErrorTermination:
        std::cerr << errormsg();
        break;

    default:
        std::cerr << "@" << _csw->GetLine() << ":" << _csw->GetColumn() << ": " << rapidjson::GetParseError_En(result.Code());
        break;
    }
    return false;
}

bool UCodeParser::Key(const char* str, rapidjson::SizeType length, bool copy)
{
    _pendingkey = str;
    return true;
}

bool UCodeParser::RawNumber(const rapidjson::UTF8<>::Ch* str, rapidjson::SizeType length, bool copy)
{
    return false;
}

bool UCodeParser::String(const char* str, rapidjson::SizeType length, bool copy)
{
    auto ok = true;
    auto path = _path + _pendingkey;
    if (path == "/fixed//ucode/")
    {
        sim::uint128_t ucode;
        if (!constructUCode(str, ucode))
            return error("error in ucode spec='" + (std::string)str + "'");

        _fixedUcode.back().ucode.push_back(ucode);
    }
    else if (path == "/fixed//description")
    {
        // not used
    }
    else if (path == "/instructions//mnemonic")
    {
        _instructions.back().mnemonic = str;
    }
    else if (path == "/instructions//op1")
    {
        _instructions.back().operand1 = str;
    }
    else if (path == "/instructions//op2")
    {
        _instructions.back().operand2 = str;
    }
    else if (path == "/instructions//opcode")
    {
        int64_t opcode;
        if (!value2Number<int64_t>(std::string(str), opcode) || opcode < 0 || opcode > 255)
            error("invalid opcode number");
        _instructions.back().opcode = (uint8_t)opcode;
    }
    else if (path == "/instructions//description")
    {
        // not used
    }
    else if (path == "/instructions//ucode/")
    {
        sim::uint128_t ucode;
        if (!constructUCode(str, ucode))
            return error("error in ucode spec='" + (std::string)str + "'");

        _instructions.back().ucode.push_back(ucode);
    }
    else if (path == "/version")
    {
        // not used
    }
    else
        return error("unexpected");

    return true;
}

void UCodeParser::extendPath()
{
    _path += _pendingkey + "/";
    _pendingkey = "";
}

void UCodeParser::shrinkPath()
{
    auto p = _path.rfind("/", _path.size() - 2) + 1;
    _path = _path.substr(0, p);
}

bool UCodeParser::StartObject()
{
    extendPath();
    if (_path == "/fixed//")
    {
        _fixedUcode.push_back(fixeducode());
    }
    else if (_path == "/instructions//")
    {
        _instructions.push_back(instruction());
    }
    return true;
}

bool UCodeParser::EndObject(rapidjson::SizeType memberCount)
{
    shrinkPath();
    return true;
}

bool UCodeParser::StartArray()
{
    extendPath();
    return true;
}

bool UCodeParser::EndArray(rapidjson::SizeType _)
{
    shrinkPath();
    return true;
}

bool UCodeParser::integer(int64_t value)
{
    auto path = _path + _pendingkey;
    if (path.starts_with("/fixed//address"))
    {
        _fixedUcode.back().offset = value;
    }
    else if (path.starts_with("/instructions//opcode"))
    {
        if (value < 0 || value > 255)
            return "invalid opcode number";
        _instructions.back().opcode = (uint8_t)value;
    }
    else
        return error("unexpected");
    return true;
}

bool UCodeParser::error(std::string msg)
{
    _errormsg = std::string("@") + std::to_string(_csw->GetLine()) + ":" + std::to_string(_csw->GetColumn()) + ": " + msg;
    return false;
}

bool UCodeParser::constructUCode(const std::string& config, sim::uint128_t &line)
{
    shared::Tokenizer tok(config);
    auto encoder = ucode().next();

    do
    {
    	std::string element;
    	std::string value;

    	if (!tok.identifier(element))
    		return false;

    	if (tok.trymatch(",") || !tok.moreTokens())
    	{
    		encoder.addConfig(element, "1");
    		continue;
    	}
    	if (!tok.match("="))
    		return false;

    	if (tok.match("["))
    	{
    		do
    		{
    			if (!tok.identifier(value))
    				return false;
    			encoder.addConfig(element, value);
    		} while (tok.match(","));

    		if (!tok.match("]"))
    			return false;
    	}
    	else
    	{
    		if (!tok.token(value, "a-zA-Z0-9_+-"))
    			return false;
    		encoder.addConfig(element, value);
    	}
    } while (tok.match(","));

    line = encoder[0];

    return !tok.moreTokens();
}