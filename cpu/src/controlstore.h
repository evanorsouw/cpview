
#ifndef _CONTROLSTORE_H_
#define _CONTROLSTORE_H_

#include <map>
#include <string>

#include "digitalsim.h"
#include "instruction.h"
#include "operand.h"
#include "part.h"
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
		sim::wire _reset;
		sim::wire _clk;
		sim::wire _irq;
		sim::wire _cachedirq;
		sim::wire _nextirq;
		int _uaddress = 0;
		static bool _staticinit;
		static std::map<const char*, operand> controlstore::_operands;

	public:
		controlstore(const controlstore& rhs) = default;
		controlstore(const sim::wire &reset, const sim::wire &clk, const sim::wire &irq, uint8_t irqinstructioncode);

		controlstore& setopcode(const sim::vector& opcode, const sim::vector& conditionflags);
		void addInstruction(const instruction &instruction);

		std::vector<std::string> load(std::string microcodefile);
		std::vector<std::string> compile(std::string controlstore, std::string origin);
		void dump(std::ostream &s) const;

		sim::vector uaddr() const { return _uaddr; }
		sim::vector ucode() const { return _ctrlstore.q(); }
		sim::wire cachedirq() const { return _cachedirq; }
		sim::wire nextirq() const { return _nextirq; }

		sim::wire busrd() const { return getDecodedWire("busrd"); }
		sim::wire buswr() const { return getDecodedWire("buswr"); }
		sim::vector seladdr() const { return getDecodedVector("seladdr"); }
		sim::vector seladdrinc() const { return getDecodedVector("seladdrinc"); }
		sim::vector seladdroff() const { return getDecodedVector("seladdroff"); }
		sim::vector selalua() const { return getDecodedVector("selalua"); }
		sim::vector selalub() const { return getDecodedVector("selalub"); }
		sim::vector selcarry() const { return getDecodedVector("selcarry"); }
		sim::vector func() const { return getDecodedVector("func"); }
		sim::wire selregin() const { return getDecodedWire("selregin"); }
		sim::wire selt2() const { return getDecodedWire("selt2"); }
		sim::wire aluoe() const { return getDecodedWire("aluoe"); }
		sim::wire enclkpc() const { return getDecodedWire("clkpc"); }
		sim::wire enclksp() const { return getDecodedWire("clksp"); }
		sim::wire enclktmp1() const { return getDecodedWire("clkt1"); }
		sim::wire enclktmp2h() const { return getDecodedWire("clkt2h"); }
		sim::wire enclktmp2l() const { return getDecodedWire("clkt2l"); }
		sim::wire enclka() const { return getDecodedWire("clka"); }
		sim::wire enclkx() const { return getDecodedWire("clkx"); }
		sim::wire enclky() const { return getDecodedWire("clky"); }
		sim::wire enclknz() const { return getDecodedWire("clknz"); }
		sim::wire enclkc() const { return getDecodedWire("clkc"); }
		sim::wire enclki() const { return getDecodedWire("clki"); }
		sim::wire clkload() const { return getDecodedWire("clkload"); }
		sim::wire clrirq() const { return getDecodedWire("clrirq"); }

	private:
		void addInstructionSteps(const instruction& instruction, size_t start, size_t end);
		sim::vector getDecodedVector(const char* key) const;
		sim::wire getDecodedWire(const char* key) const;
	};
}

#endif
