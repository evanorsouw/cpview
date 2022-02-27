
#include <string>

#include "instruction.h"

#include <iomanip>
#include <sstream>

#include "operand.h"

using namespace assemble;

instruction::info instruction::_unorderedInstructions[] = {
	info{"res", 0x00, addressingMode::Implied, operand::None, operand::None},
	info{"nop", 0x01, addressingMode::Implied, operand::None, operand::None},
	info{"inc", 0x02, addressingMode::Implied, operand::X, operand::None},
	info{"dec", 0x03, addressingMode::Implied, operand::X, operand::None},
	info{"mov", 0x04, addressingMode::Literal, operand::X, operand::None},
	info{"mov", 0x05, addressingMode::Address, operand::X, operand::Address},
	info{"jnz", 0x10, addressingMode::PCRelative, operand::Literal, operand::None},
};

std::shared_ptr<instruction> instruction::_orderedInstructions[256];
bool instruction::_initialized;

std::shared_ptr<instruction> instruction::forOpcode(int opcode)
{
	if (opcode < 0 || opcode > 255)
		throw new std::exception(("invalid opcode='" + std::to_string(opcode) + "'").c_str());

	if (!_initialized)
	{
		_initialized = true;
		for (auto i = 0u; i < std::size(_unorderedInstructions); ++i)
		{
			auto& info = _unorderedInstructions[i];
			if (info.opcode < 0 || info.opcode > 255)
				throw new std::exception(("invalid opcode='" + std::to_string(opcode) + "'").c_str());

			_orderedInstructions[info.opcode] = std::make_shared<instruction>(info);
		}
	}
	return _orderedInstructions[opcode];
}

std::string instruction::disassemble(uint8_t opcode, uint8_t b1, uint8_t b2, uint32_t pc)
{
	auto inst = forOpcode(opcode);
	if (!inst)
		return std::to_string(opcode);

	return inst->format(b1, b2, pc);
}

std::string instruction::format(uint8_t b1, uint8_t b2, uint32_t pc) const
{
	std::stringstream ss;
	ss << _info.mnemonic;

	ss << std::hex << std::setfill('0');
	if (_info.operand1 != operand::None)
		ss << " ";
	formatOperand(ss, _info.operand1, b1, b2, pc);
	if (_info.operand2 != operand::None)
		ss << ", ";
	formatOperand(ss, _info.operand2, b1, b2, pc);

	return ss.str();
}

void instruction::formatOperand(std::stringstream& ss, const operand& operand, uint8_t b1, uint8_t b2, uint32_t pc) const
{
	if (operand == operand::X)
	{
		ss << "X";
	}
	else if (operand == operand::A)
	{
		ss << "A";
	}
	else if (operand == operand::Literal)
	{
		if (_info.mode == addressingMode::PCRelative)
		{
			ss << "$" << std::setw(4) << ((int)pc + (int8_t)b1);
		}
		else
		{
			ss << "#" << std::setw(2) << (int)b1;
		}
	}
	else if (operand == operand::Address)
	{
		ss << "$" << std::setw(2) << (int)b1 << (int)b2;
	}
}
