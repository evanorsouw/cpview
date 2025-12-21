
#ifndef _INSTRUCTIONS_H_
#define _INSTRUCTIONS_H_

#include <map>
#include <string>
#include <vector>

#include "conditionvalue.h"
#include "digitalsim.h"
#include "operand.h"

namespace cpview
{
	class instruction
	{
	private:
		struct microstepfield
		{
			const char* field;
			std::vector<const char*>values;
			int size;
			int offset;
		};

	private:
		static std::vector<microstepfield> _microcodefields;
		static std::vector<conditionvalue> _conditions;
		static bool _staticinit;
		int _opcode;
		std::string _mnemonic;
		operand _operand1;
		operand _operand2;
		int _size;
		int _cycles;
		std::vector<uint64_t> _ucode;
		conditionvalue* _condition;
		size_t _ibranch;

	public:
		instruction() : instruction(-1, "", operand::None, operand::None) {}
		instruction(int opcode, std::string mnemonic, operand operand1, operand operand2);

		int opcode() const { return _opcode; }
		int cycles() const { return _cycles; }
		int size() const { return _size; }
		const std::string& mnemonic() const { return _mnemonic; }
		uint64_t ucode(size_t idx) const { return _ucode[idx]; }
		size_t ucodesize() const { return _ucode.size(); }

		std::string disassemble(uint16_t pc, std::function<uint8_t(uint16_t addr)> memory) const;
		static std::vector<uint8_t> assemble(uint16_t pc, const std::string &line, const std::vector<instruction>& instructions);

		bool hasBranch() const { return _condition != nullptr; }
		size_t iBranch() const { return _ibranch; }
		const conditionvalue &condition() const { return *_condition; }

		static sim::vector getFieldVector(const sim::vector& vector, const char* field);

		// builder methods
		instruction& busrd();
		instruction& buswr();
		instruction& addr(const char* sel);
		instruction& addrinc(const char* sel);
		instruction& addrinc(int value);
		instruction& addroff(const char* sel);
		instruction& addroff(int value);
		instruction& alua(const char* sel);
		instruction& alub(const char* sel);
		instruction& alub(int sel);
		instruction& carry(const char* sel);
		instruction& carry(int sel);
		instruction& flags(const char* sel);
		instruction& flags(int value);
		instruction& func(const char* sel);
		instruction& regin(const char* sel);
		instruction& t2(const char* sel);
		instruction& aluoe();
		instruction& clrirq();
		instruction& clock(const char* c1) { return clock(c1, nullptr); }
		instruction& clock(const char* c1, const char* c2) { return clock(c1, c2, nullptr); }
		instruction& clock(const char* c1, const char* c2, const char* c3) { return clock(c1, c2, c3, nullptr); }
		instruction& clock(const char* c1, const char* c2, const char* c3, const char* c4) { return clock(c1, c2, c3, c4, nullptr); }
		instruction& clock(const char* c1, const char* c2, const char* c3, const char* c4, const char* c5) { return clock(c1, c2, c3, c4, c5, nullptr); }
		instruction& clock(const char* c1, const char* c2, const char* c3, const char* c4, const char* c5, const char* c6);

		instruction& nextStep();
		instruction& branch(const char *condition);

	private:
		static void initializeStatics();
		uint64_t getmask(const char* field, const char* value) const;
		instruction& addMaskToStep(uint64_t mask);
		static void createOperand(std::stringstream& ss, operand operand, uint8_t b1, uint8_t b2, uint16_t pc);
		static bool assembleOperand(const std::string& txt, std::vector<uint8_t>& bytes, operand &op);
		static bool addBytes(std::vector<uint8_t> &bytes, int n, const std::string& val);
		static int sizeOfOperand(operand operand);
	};
}

#endif
