
#ifndef _INSTRUCTIONS_H_
#define _INSTRUCTIONS_H_

#include <memory>
#include <string>
#include <vector>

#include "addressingmode.h"
#include "operand.h"

namespace assemble
{
	class instruction
	{
	public:
		struct info
		{
			const char* mnemonic;
			int opcode;
			const addressingMode &mode;
			const operand &operand1;
			const operand &operand2;
		};
		static info _unorderedInstructions[];
		static std::shared_ptr<instruction> _orderedInstructions[256];
		static bool _initialized;

		const info& _info;

	public:
		instruction(info& info) : _info(info) {}

		static std::shared_ptr<instruction> forOpcode(int opcode);
		static std::string disassemble(uint8_t opcode, uint8_t b1, uint8_t b2, uint32_t pc);

		int opcode() const { return _info.opcode; }
		const std::string& mnemonic() const { return _info.mnemonic; }
		const addressingMode& addressingMode() const { return _info.mode; }
		int instructionsize() const { return _info.mode.instructionSize(); }

		std::string format(uint8_t b1, uint8_t b2, uint32_t pc) const;

	private:
		void formatOperand(std::stringstream& ss, const operand& operand, uint8_t b1, uint8_t b2, uint32_t pc) const;
	};
}

#endif
