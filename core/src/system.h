
#ifndef _SYSTEM_H_
#define _SYSTEM_H_

#include <memory>

#include "systemstate.h"

namespace sim 
{
	class clock;

	class system
	{
	private:
		std::shared_ptr<systemstate> _state;

	public:
		system();
		system(std::shared_ptr<systemstate> state) : _state(state) {}
		system(const system& rhs) = default;

		void verifySame(const std::shared_ptr<systemstate> rhs) const { verifySame(_state, rhs); }
		static void verifySame(const std::shared_ptr<systemstate> lhs, const std::shared_ptr<systemstate> rhs) {
			if (lhs.get() != rhs.get())
				throw std::invalid_argument("attempt to combine different systems");
		}

		bool operator==(const system& rhs) const { return state() == rhs.state(); }

		void registercomponent(std::shared_ptr<componentstate> component);

		wire low() { return wire(_state, 0); }
		wire high() { return wire(_state, 1); }
		wire undefined() { return wire(_state, 2); }
		wire createwire(const wirestate initialsize);
		wire createwire() { return createwire(wirestate::undefined()); }
		wire getwire(uint32_t idx) { return wire(_state, idx); }
		wirestate getwirestate(const wire &wire) const;
		void setwirestate(const wire& wire, wirestate state);
		void setwirestate(const wire& wire, wirestate state, uint32_t latency);

		wallclock now() const { return _state->now; }
		void step(uint32_t ticks) { step(_state->now + ticks); }
		void step(const wallclock& targettime);
		wallclock system::stepTillStable();
		void stepTillStableBeforeEdge(const sim::clock &clk);

		std::shared_ptr<systemstate> state() const { return _state; }

	private:
		void progress();
		void fixWirestates() const;
		wallclock stableWirestates() const;
	};
}

#endif
