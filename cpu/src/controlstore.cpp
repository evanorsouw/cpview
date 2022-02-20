
#include <algorithm>
#include <fstream>
#include <sstream>
#include <regex>
#include <string>

#include "digitalsim.h"
#include "controlstore.h"
#include "tokenizer.h"

using namespace sim;
using namespace cpview;  

bool controlstore::_staticinit;

std::vector<controlstore::microstepfield> controlstore::_instructionfields = std::vector<controlstore::microstepfield>{
	{"instruction",{"<hex>"},8},
	{"c",{"0","1","x=-1"},1},
	{"z",{"0","1","x=-1"},1},
	{"n",{"0","1","x=-1"},1},
	{"step",{"0","1","2","3","4","5","6","7"}}
};

std::vector<controlstore::microstepfield> controlstore::_microcodefields = std::vector<controlstore::microstepfield>{
	/* @0 */  {"busrd",{"0","1"}},
	/* @1 */  {"buswr",{"0","1"}},
	/* @2 */  {"seladdr",{"pc","sp","tmp"}},
	/* @4 */  {"seladdrinc",{"0","1","-1", "bus"}},
	/* @6 */  {"seladdroff",{"0","x"}},
	/* @7 */  {"selalua",{"pch","pcl","sph","spl","tmph","tmpl","x","acc","flags"}},
	/* @11 */ {"selalub",{"0","1","-1","bus"}},
	/* @13 */ {"selflags",{"bus","flags"}},
	/* @14 */ {"selcarry",{"0","1","flags"}},
	/* @16 */ {"func",{"a","b","and","or","xor","not","adc","shl","shr"}},
	/* @20 */ {"aluoe",{"0","1"}},
	/* @21 */ {"clkpc",{"0","1"}},
	/* @22 */ {"clksp",{"0","1"}},
	/* @23 */ {"clktmpl",{"0","1"}},
	/* @24 */ {"clktmph",{"0","1"}},
	/* @25 */ {"clkx",{"0","1"}},
	/* @26 */ {"clkacc",{"0","1"}},
	/* @27 */ {"clknz",{"0","1"}},
	/* @28 */ {"clkc",{"0","1"}},
	/* @29 */ {"clkins",{"0","1"}},
	/* @30 */ {"step",{"0","1","2","3","4","5","6","7"}}
};


controlstore::controlstore(const sim::vector &address)
	: part(address.getsystem(), "controlstore", "ctrl")
	, _address(address)
	, _decoded(address.getsystem())
	, _ctrlstore(getsystem(), "CONTROLSTORE", 14, 33)
{
	if (!_staticinit)
	{
		initializeStatics();
		_staticinit = true;
	}
	_ctrlstore.setaddress(address);
	_ctrlstore.setcs(this->getsystem().low());
	_ctrlstore.setoe(this->getsystem().low());
	_ctrlstore.setwe(this->getsystem().high());
	_decoded = _ctrlstore.q();
}

std::vector<std::string> controlstore::load(std::string microcodefile)
{
	std::ifstream file(microcodefile, std::ios::in);
	std::stringstream ss;
	ss << file.rdbuf();
	return compile(ss.str(), microcodefile);
}

std::vector<std::string> controlstore::compile(std::string controlstore, std::string source)
{
	tokenizer tok(controlstore, source);
	_errors.clear();

	while (!tok.isEof())
	{
		if (!compileInstruction(tok))
		{
			alignParser(tok);
		}
	}
	return _errors;
}

void controlstore::initializeStatics()
{
	initializeMicrostep(_instructionfields);
	initializeMicrostep(_microcodefields);
}

void controlstore::initializeMicrostep(std::vector<microstepfield> &steps)
{
	int offset = 0;
	for (auto i=0u; i< steps.size(); ++i)
	{
		auto& step = steps[i];
		if (step.size == 0)
		{
			auto nvalues = step.values.size();
			step.size = static_cast<int>(std::ceil(std::log(nvalues) / std::log(2)));
		}
		step.offset = offset;
		offset += step.size;
	}
}
void controlstore::alignParser(tokenizer& tok)
{
	while (!tok.isEof())
	{
		while (!tok.isEof() && tok.head() != '\n')
			tok.advance();

		tok.skipWhites();
		if (tok.trymatch("in"))
			return;
	}
}

bool controlstore::compileInstruction(tokenizer& tok)
{
	if (!tok.match("in"))
		return addError(tok.location() + ": error: expected keyword 'in'");

	std::map<std::string, int> instructionProperties;
	if (!parseKeyValueSet(tok, instructionProperties, _instructionfields))
		return false;

	for (auto step = 0; step < 8; ++step)
	{
		int value;
		if (!tok.parseInteger(value))
		{
			tok.skipWhites();
			if (tok.isEof() || tok.trymatch("in"))
				break;
			return addError(tok.location() + ": error: expected step number '" + std::to_string(step) + "'");
		}
		if (value != step)
			return addError(tok.location() + 
				": error: expected step number '" + std::to_string(step) + "' instead of '" + std::to_string(value) + "'");

		std::map<std::string, int> stepProps;
		if (!parseKeyValueSet(tok, stepProps, _microcodefields))
			return false;

		auto insProps = instructionProperties;
		insProps["step"] = step;

		processInstructionStep(insProps, stepProps);
	}

	return true;
}

bool controlstore::processInstructionStep(const std::map<std::string, int> &insSet, const std::map<std::string, int> &stepSet)
{
	long address = 0;
	for (auto it = insSet.begin(); it != insSet.end(); ++it)
	{
		auto itins = std::find_if(_instructionfields.begin(), _instructionfields.end(), [&](microstepfield ip) {return ip.field == it->first; });
		if (itins == _instructionfields.end())
			return addError("instruction field='" + it->first + "' is unknown");
		auto value = it->second;
		if (value == -1) {
			std::map copyInsSet(insSet);
			copyInsSet[it->first] = 0;
			if (!processInstructionStep(copyInsSet, stepSet))
				return false;
			copyInsSet[it->first] = 1;
			if (!processInstructionStep(copyInsSet, stepSet))
				return false;
			return true;
		}
		value = (value & ~(~0ll << itins->size)) << itins->offset;
		address |= value;
	}

	long long data = 0;
	for (auto it = stepSet.begin(); it != stepSet.end(); ++it)
	{
		auto itstep = std::find_if(_microcodefields.begin(), _microcodefields.end(), [&](microstepfield ip) {return ip.field == it->first; });
		if (itstep == _microcodefields.end())
			return addError("step field='" + it->first + "' is unknown");
		auto value = static_cast<long long>(it->second);
		value = (value & ~(~0ll << itstep->size)) << itstep->offset;
		data |= value;
	}

	_ctrlstore.setword(address, data);

	return true;
}

bool controlstore::parseKeyValueSet(tokenizer& tok, std::map < std::string, int> & values, const std::vector<microstepfield> &keys)
{
	if (!tok.match("{"))
		return addError(tok.location() + " error: expected '{'");

	auto first = true;
	for (;;)
	{
		if (tok.match("}"))
			return true;

		if (!first && !tok.match(","))
			return addError(tok.location() + " error: expected ',' to start a new field or '}' to terminate the field=value sequence");
		first = false;

		std::string name, value;
		if (!parseFieldName(tok, name))
			return addError(tok.location() + " error: expected <field> or field=<value>");

		auto itkey = std::find_if(keys.begin(), keys.end(), [&](const microstepfield& ip) {return ip.field == name; });
		if (itkey == keys.end())
			return addError(tok.location() + " error: unrecognized field='" + name + "'");

		auto gotvalue = false;
		if (tok.match("="))
		{
			if (!parseFieldValue(tok, value))
				return addError(tok.location() + " error: field=<value>");
			gotvalue = true;
		}

		auto match = false;
		if (gotvalue)
		{
			auto ivalue = 0;
			for (; ivalue < itkey->values.size(); ++ivalue)
			{
				auto refval = itkey->values[ivalue];
				if (refval == std::string("<hex>"))
				{
					match = hextoint(value, ivalue);
				}
				else if (refval == std::string("x=-1") && value == std::string("x"))
				{
					match = true;
					ivalue = -1;
				}
				else
				{
					match = (itkey->values[ivalue] == std::string(value));
				}
				if (match)
				{
					values[name] = ivalue;
					break;
				}
			}
		}
		else if (itkey->values.size() == 2 && itkey->values[0]==std::string("0") && itkey->values[1]==std::string("1"))
		{
			// binary fields with value {'0','1'} (and in this order) may be used by name only indicating 1 where absence will default to 0.
			values[name] = 1;
			match = true;
		}

		if (!match)
		{
			if (gotvalue)
			{
				return addError(tok.location() + " error: invalid value='" + value + "'");
			}
			else
			{
				return addError(tok.location() + " error: field='" + name + "' does not have a value");
			}
		}
	}
}

bool controlstore::addError(const std::string &error)
{
	_errors.push_back(error);
	return false;
}

bool controlstore::parseFieldName(tokenizer& tok, std::string& name)
{
	return parseFieldValue(tok, name);
}

bool controlstore::parseFieldValue(tokenizer& tok, std::string& value)
{
	tok.skipWhites();

	value = "";
	while (::isalnum(tok.head()) || tok.head() == '-')
	{
		value += tok.next();
	}

	return !value.empty();
}

bool controlstore::hextoint(std::string s, int &v)
{
	v = 0;
	int n;
	for (int i = 0; i < s.length(); ++i)
	{
		if (!hextoint(s[i], n))
			return false;
		v = (v << 4) | n;
	}
	return true;
}

bool controlstore::hextoint(char c, int &v)
{
	if (::isdigit(c))
	{
		v = c - '0';
		return true;
	}
	c = ::tolower(c);
	if (c >= 'a' && c <= 'f')
	{
		v = c - 'a' + 10;
		return true;
	}
	return false;
}

sim::vector controlstore::getDecodedVector(const char *field) const
{
	auto it = std::find_if(_microcodefields.begin(), _microcodefields.end(), [=](const microstepfield& stp) {return !strcmp(stp.field, field); });
	if (it == _microcodefields.end())
		throw new std::exception(("invalid decoded field='" + std::string(field) + "' requested").c_str());
	return _decoded.sub(it->offset, it->size);
}

sim::wire controlstore::getDecodedWire(const char* field) const
{
	auto it = std::find_if(_microcodefields.begin(), _microcodefields.end(), [=](const microstepfield& stp) {return !strcmp(stp.field, field); });
	if (it == _microcodefields.end())
		throw new std::exception(("invalid decoded field='" + std::string(field) + "' requested").c_str());
	if (it->size != 1)
		throw new std::exception(("cannot retrieve decoded vector field='" + std::string(field) + "' as wire").c_str());
	return _decoded[it->offset];
}

