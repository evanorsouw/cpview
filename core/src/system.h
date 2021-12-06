
#ifndef _SYSTEM_H_
#define _SYSTEM_H_

#include <memory>
#include <vector>

#include "and.h"
#include "componentstate.h"
#include "wirestate.h"
#include "timedwirestate.h"
#include "wallclock.h"
#include "wire.h" 

namespace sim 
{
	class system
	{
	private:
		std::vector<std::shared_ptr<componentstate>> _components;
		uint32_t _allocatedWires = 0;
		std::vector<timedwirestate> _wirestates;
		std::vector<wirestate> _cachedwirestates;
		wallclock _now;
		uint32_t _fluctuation = 1;

	public:
		system();
		system(const system& rhs) = default;

		void registercomponent(std::shared_ptr<componentstate> component);

		wire low() const { return wire(0); }
		wire high() const { return wire(1); }
		wire undefined() const { return wire(2); }
		wire createwire();
		wire getwire(uint32_t idx) const { return idx; }
		wirestate getwirestate(wire wire) const { return _cachedwirestates[wire.id()]; }
		void setwirestate(wire wire, wirestate state, wallclock stabletime);
		wallclock getstabletime(uint32_t latency);

		void step(uint32_t ticks) { step(_now + ticks); }
		void step(const wallclock& targettime);

	private:
		wallclock progress();
	};

}

#endif
