
#ifndef _CPU_H_
#define _CPU_H_

#include "bus.h"
#include "part.h"
#include "system.h"
#include "vector.h"

namespace sim
{
	class cpu : public part
	{
	public:
		enum registers {
			ADDRESS,
			X,
			A,
			PC,
			SP,
			TMPL,
			TMPH,
			ALU
		};
	private:
		bus _databus;
		wire _memread;
		wire _memwrite;
		std::vector<sim::vector> _vectors;

	public:
		cpu(const cpu& rhs) = default;
		cpu(wire clk);

		vector address() const { return _vectors[registers::ADDRESS]; }
		bus databus() const { return _databus; }
		wire rd() const { return _memread; }
		wire wr() const { return _memwrite; }

		vector x() const { return _vectors[registers::X]; }
		vector a() const { return _vectors[registers::A]; }
		vector pc() const { return _vectors[registers::PC]; }
		vector sp() const { return _vectors[registers::SP]; }
		vector tmpl() const { return _vectors[registers::TMPL]; }
		vector tmph() const { return _vectors[registers::TMPH]; }
	};
}

#endif
