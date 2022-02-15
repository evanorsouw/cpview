
#ifndef _CPU_H_
#define _CPU_H_

#include "bus.h"
#include "part.h"
#include "system.h"
#include "vector.h"
#include "controlstore.h"

namespace cpview
{
	class cpu : public sim::part
	{
	public:
		enum viewpoints {
			PCLK,
			CYCLES,
			ADDRESSBUS,
			BASEADDR,
			NEXTADD,
			NEXTADDR,
			ALUA,
			ALUB,
			ALU,
			CIN,
			COUT,
			PC,
			SP,
			TMPH,
			TMPL,
			X,
			ACC,
			FLAGS,
			INS,
			STEP,
			UADDR
		};
	private:
		sim::bus _databus;
		sim::wire _memread;
		sim::wire _memwrite;
		std::vector<sim::vector> _vectors;
		std::shared_ptr<cpview::controlstore> _controlstore;

	public:
		cpu(const cpu& rhs) = default;
		cpu(sim::wire clk, sim::wire reset, std::string microfile);

		const cpview::controlstore &controlstore() const { return *_controlstore; }
		sim::bus databus() const { return _databus; }
		sim::wire rd() const { return _memread; }
		sim::wire wr() const { return _memwrite; }

		sim::vector pclk() const { return _vectors[viewpoints::PCLK]; }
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
		sim::vector tmpl() const { return _vectors[viewpoints::TMPL]; }
		sim::vector tmph() const { return _vectors[viewpoints::TMPH]; }
		sim::vector x() const { return _vectors[viewpoints::X]; }
		sim::vector acc() const { return _vectors[viewpoints::ACC]; }
		sim::vector flags() const { return _vectors[viewpoints::FLAGS]; }
		sim::vector ins() const { return _vectors[viewpoints::INS]; }
		sim::vector step() const { return _vectors[viewpoints::STEP]; }
		sim::vector uaddr() const { return _vectors[viewpoints::UADDR]; }
	};
}

#endif
