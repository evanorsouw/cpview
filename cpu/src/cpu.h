
#ifndef _CPU_H_
#define _CPU_H_

#include "bus.h"
#include "part.h"
#include "vector.h"
#include "controlstore.h"

namespace cpview
{
	class cpu : public sim::part
	{
	public:
		enum viewpoints {
			CYCLES,
			ADDRESSBUS,
			BASEADDR,
			NEXTADD,
			NEXTADDR,
			OFFADD,
			ALUA,
			ALUB,
			ALU,
			CIN,
			COUT,
			PC,
			SP,
			TMP1,
			TMP2,
			ACC,
			X,
			Y,
			FLAGS
		};
	private:
		sim::wire _clk;
		sim::wire _reset;
		sim::wire _irq;
		sim::bus _databus;
		sim::wire _memread;
		sim::wire _memwrite;
		std::vector<sim::vector> _vectors;
		std::shared_ptr<controlstore> _controlstore;
		std::map<uint8_t, instruction> _instructions;

		const int HIR_OPCODE = 0xEE;

	public:
		cpu(const cpu& rhs) = default;
		cpu(const sim::wire& clk, const sim::wire& reset, const sim::wire &irq);

		const controlstore &controlstore() const { return *_controlstore; }
		sim::bus databus() const { return _databus; }
		sim::wire rd() const { return _memread; }
		sim::wire wr() const { return _memwrite; }
		sim::wire clk() const { return _clk; }
		sim::wire reset() const { return _reset; }
		sim::wire irq() const { return _irq; }

		const std::vector<instruction> instructions() const;
		const instruction& getInstruction(int opcode) const;
		const instruction& getInstruction(const std::string &code) const;
		bool instructionstart() const { return _controlstore->clkload().state().isLogicHigh(); }
		uint32_t factualpc() const { return (uint32_t)((rd().state().isLogicHigh() && instructionstart()) ? address() : pc()).getvalue(); }

		std::vector<uint8_t> assemble(uint16_t base, const std::string& code) const;

		sim::vector cycles() const { return _vectors[viewpoints::CYCLES]; }
		sim::vector address() const { return _vectors[viewpoints::ADDRESSBUS]; }
		sim::vector baseaddress() const { return _vectors[viewpoints::BASEADDR]; }
		sim::vector nextadd() const { return _vectors[viewpoints::NEXTADD]; }
		sim::vector nextaddr() const { return _vectors[viewpoints::NEXTADDR]; }
		sim::vector alua() const { return _vectors[viewpoints::ALUA]; }
		sim::vector alub() const { return _vectors[viewpoints::ALUB]; }
		sim::vector alu() const { return _vectors[viewpoints::ALU]; }
		sim::vector cin() const { return _vectors[viewpoints::CIN]; }
		sim::vector cout() const { return _vectors[viewpoints::COUT]; }
		sim::vector pc() const { return _vectors[viewpoints::PC]; }
		sim::vector sp() const { return _vectors[viewpoints::SP]; }
		sim::vector tmp1() const { return _vectors[viewpoints::TMP1]; }
		sim::vector tmp2() const { return _vectors[viewpoints::TMP2]; }
		sim::vector a() const { return _vectors[viewpoints::ACC]; }
		sim::vector x() const { return _vectors[viewpoints::X]; }
		sim::vector y() const { return _vectors[viewpoints::Y]; }
		sim::vector flags() const { return _vectors[viewpoints::FLAGS]; }

	private:
		void addInstructions();
		void addInstruction(const instruction& instruction);
	};
}

#endif
