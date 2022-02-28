
#ifndef _CONTROLSTORE_H_
#define _CONTROLSTORE_H_

#include <iostream>
#include <map>
#include <set>
#include <string>

#include "conditionvalue.h"
#include "instruction.h"
#include "part.h"
#include "operand.h"
#include "tokenizer.h"
#include "vector.h"

namespace cpview
{
	class controlstore : public sim::part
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
		sim::clockedlatch _uaddr;
		sim::wire _condition;
		sim::vector _conditionflags;
		std::vector<std::string> _errors;
		sim::memory _addrstore;
		sim::memory _ctrlstore;
		sim::mux _incaddrmux;
		sim::mux _opcodeaddrmux;
		sim::adder _adder;
		int _uaddress = 0;
		static bool _staticinit;
		static std::vector<microstepfield> _microcodefields;
		static std::vector<conditionvalue> _conditions;
		static std::map<const char*, operand> controlstore::_operands;
		std::map<int, instruction> _instructions;

	public:
		controlstore(const controlstore& rhs) = default;
		controlstore(const sim::wire &reset, const sim::wire &clk);

		void addInstruction(const instruction &instruction);

		controlstore& setopcode(const sim::vector& opcode, const sim::vector& conditionflags);

		std::vector<std::string> load(std::string microcodefile);
		std::vector<std::string> compile(std::string controlstore, std::string origin);
		void dump(std::ostream &s) const;

		std::map<int, instruction> instructions() const { return _instructions; }

		sim::vector uaddr() const { return _uaddr; }
		sim::vector ucode() const { return _ctrlstore.q(); }

		sim::wire busrd() const { return getDecodedWire("busrd"); }
		sim::wire buswr() const { return getDecodedWire("buswr"); }
		sim::vector seladdr() const { return getDecodedVector("seladdr"); }
		sim::vector seladdrinc() const { return getDecodedVector("seladdrinc"); }
		sim::vector seladdroff() const { return getDecodedVector("seladdroff"); }
		sim::vector selalua() const { return getDecodedVector("selalua"); }
		sim::vector selalub() const { return getDecodedVector("selalub"); }
		sim::wire selflags() const { return getDecodedWire("selflags"); }
		sim::vector selcarry() const { return getDecodedVector("selcarry"); }
		sim::vector func() const { return getDecodedVector("func"); }
		sim::wire aluoe() const { return getDecodedWire("aluoe"); }
		sim::wire enclkpc() const { return getDecodedWire("clkpc"); }
		sim::wire enclksp() const { return getDecodedWire("clksp"); }
		sim::wire enclktmp1() const { return getDecodedWire("clktmp1"); }
		sim::wire enclktmp2h() const { return getDecodedWire("clktmp2h"); }
		sim::wire enclktmp2l() const { return getDecodedWire("clktmp2l"); }
		sim::wire enclkx() const { return getDecodedWire("clkx"); }
		sim::wire enclka() const { return getDecodedWire("clka"); }
		sim::wire enclknz() const { return getDecodedWire("clknz"); }
		sim::wire enclkc() const { return getDecodedWire("clkc"); }
		sim::wire clkload() const { return getDecodedWire("clkload"); }

	private:
		void initializeStatics();
		void initializeMicrostep(std::vector<microstepfield>& steps);
		void addInstructionSteps(const instruction& instruction, size_t start, size_t end);
		void alignParser(tokenizer& tok);
		bool parseInstructionFields(tokenizer& tok, instruction& info);
		bool parseOperand(tokenizer& tok, operand &operand);
		bool compileInstruction(tokenizer& tok);
		bool parseInstruction(tokenizer &tok);
		bool parseConditionalInstruction(tokenizer &tok, instruction &info, conditionvalue *condition);
		bool parseKeyValueSet(tokenizer& tok, std::map<std::string, int>& values, const std::vector<microstepfield>& keys);
		long long assembleStepCode(const std::map<std::string, int>& stepfields);
		bool addError(const std::string& error);
		bool parseFieldName(tokenizer& tok, std::string& name);
		bool parseFieldValue(tokenizer& tok, std::string& value);
		bool hextoint(std::string s, int& v);
		bool hextoint(char c, int& v);
		sim::vector getDecodedVector(const char* key) const;
		sim::wire getDecodedWire(const char* key) const;
	};
}

#endif
