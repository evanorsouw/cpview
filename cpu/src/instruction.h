
#ifndef _INSTRUCTIONS_H_
#define _INSTRUCTIONS_H_

#include "operand.h"

namespace cpview
{
	class instruction
	{
	private:
		int _opcode;
		std::string _mnemonic;
		operand _operand1;
		operand _operand2;
		int _size;
		int _cycles1;
		int _cycles2;

	public:
		instruction() : instruction(-1,"",operand::None,operand::None){}
		instruction(int opcode, std::string mnemonic, operand operand1, operand operand2);

		int opcode() const { return _opcode; }
		const std::string& mnemonic() const { return _mnemonic; }

		std::string disassemble(uint8_t b1, uint8_t  b2, uint16_t pc);

	private:
		void createOperand(std::stringstream& ss, operand operand, uint8_t b1, uint8_t b2, uint16_t pc);
	};
}

#endif
