
#ifndef _GATE_H_
#define _GATE_H_

#include "component.h"

namespace sim
{
	class system;

	class gate : public component
	{
	protected:
		gate(const sim::system& sys, simtype type, const std::string& name, uint32_t latency,
			uint32_t ninputs, uint32_t noutputs,
			std::function<void(systemstate*, const componentstate*)> process)
			: component(sys, type, name, latency, ninputs, noutputs, process) {}

	public:
		wire getinput(uint32_t idx) const { return component::getinput(idx); }
		void setinput(uint32_t idx, const wire& w) { component::setinput(idx, w); }

		wire q() const { return getoutput(0); }

		operator wire() const { return q(); }
	};
}

#endif
