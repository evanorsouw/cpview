
#ifndef _GATE_H_
#define _GATE_H_

#include "component.h"

namespace sim
{
	class system;

	class gate : public component
	{
	protected:
		gate(const sim::system& sys, const std::string& name, uint32_t latency,
			uint32_t ninputs, uint32_t noutputs, bool is_clock,
			std::function<void(systemstate*, const componentstate*)> process)
			: component(sys, name, latency, ninputs, noutputs, is_clock, process) {}

	public:
		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return q() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return q() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return q() ^ rhs; }
		wire operator!() const { return !q(); }

		wire q() const { return getoutput(0); }

		operator wire() const { return q(); }
	};
}

#endif
