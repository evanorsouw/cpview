
#include <iomanip>
#include <string>
#include <sstream>

#include "instruction.h"

using namespace cpview;

instruction::instruction(int opcode, std::string mnemonic, operand operand1, operand operand2)
	: _opcode{ opcode }
	, _mnemonic{ std::move(mnemonic) }
	, _operand1{operand1}
	, _operand2{operand2}
	, _size{0}
	, _cycles1{0}
	, _cycles2{0}
{
}

std::string instruction::disassemble(uint8_t b1, uint8_t  b2, uint16_t pc)
{
	std::stringstream ss;

	ss << _mnemonic;
	if (_operand1!=operand::None)
	{
		ss << " ";
		createOperand(ss, _operand1, b1, b2, pc);

		if (_operand2 != operand::None)
		{
			ss << ",";
			createOperand(ss, _operand2, b1, b2, pc);
		}
	}
	return ss.str();
}

void instruction::createOperand(std::stringstream& ss, operand operand, uint8_t b1, uint8_t b2, uint16_t pc)
{
	ss << std::hex << std::setfill('0');
	switch (operand)
	{
	case operand::None:
		break;
	case operand::X:
		ss << "X";
		break;
	case operand::A:
		ss << "A";
		break;
	case operand::Literal:
		ss << "#$" << std::setw(2) << (int)b1;
		break;
	case operand::Indexed:
		ss << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+X";
		break;
	case operand::Absolute:
		ss << "$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2;
		break;
	case operand::Indirect:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "]";
		break;
	case operand::IndirectIndexed:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "]+X";
		break;
	case operand::IndexedIndirect:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+X]";
		break;
	case operand::PCRelative:
		ss << "$" << std::hex << std::setfill('0') << std::setw(4) << (pc + (int8_t)b1);
		break;
	}
}

