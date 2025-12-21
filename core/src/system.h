
#ifndef _SYSTEM_H_
#define _SYSTEM_H_

#include <functional>
#include <memory>

#include "systemstate.h"
#include "wire.h"

namespace sim 
{
	class component;
	class clock;

	/* @brief Class wrapping the wire state of an entire digital circuit adding clock and timing logic
	 * Given an average digital circuitry, typically 1 system instance exists.
	 */
	class system
	{
	private:
		std::shared_ptr<systemstate> _state;

	public:
		system();
		system(std::shared_ptr<systemstate> state) : _state(state) {}
		system(const system& rhs) = default;

		void verifySame(const system& rhs) const { verifySame(_state, rhs.state()); }
		static void verifySame(const system& lhs, const system& rhs) { return verifySame(lhs.state(), rhs.state()); }		
		static void verifySame(const std::shared_ptr<systemstate> lhs, const std::shared_ptr<systemstate> rhs)
		{
			if (lhs.get() != rhs.get())
				throw std::invalid_argument("attempt to combine different systems");
		}

		bool operator==(const system& rhs) const { return state() == rhs.state(); }

		void registercomponent(std::shared_ptr<componentstate> component) const;

		/* @returns a wire that is always logic 0 */
		wire low() const { return wire(_state, systemstate::id_low); }

		/* @returns a wire that is always logic 1 */
		wire high() const { return wire(_state, systemstate::id_high); }

		/* @returns a wire that always has an undefined level. */
		wire undefined() const { return wire(_state, systemstate::id_undefined); }

		/* @brief Creates a wire to be used somewhere in the circuit.
		 * @param initialstate the initial state of the wire like 0, 1 or undefined</param>
		 * @returns the allocated wire 
		 */
		wire createwire(wirestate initialstate) const;

		wire createwire() const { return createwire(wirestate::undefined()); }
		wire getwire(uint32_t idx) const { return wire(_state, idx); }
		wirestate getwirestate(const wire &wire) const;
		void setwirestate(const wire& wire, wirestate state) const;
		void setwirestate(const wire& wire, wirestate state, uint32_t latency) const;

		wallclock now() const { return _state->now; }
		void step(uint32_t ticks) const { stepUntil(_state->now + ticks); }
		void stepUntil(const wallclock& targettime) const;
		wallclock stepTillStable() const;
		void stepRisingEdges(const wire &clk, int n=1) const;
		void stepTillClockedCondition(const wire& clk, std::function<bool()> condition) const;

		std::shared_ptr<systemstate> state() const { return _state; }

	private:
		void processAllComponents() const;
		void updateWireStatesForTime() const;
		wallclock findTimeWhenAnyWireBecomesStable() const;
		componentstate *getClockForWire(const wire& clk) const;
		void stepRisingEdges(const componentstate* clk, int n) const;
		void stepTillClockedCondition(const componentstate* clk, std::function<bool()> condition) const;
	};
}

#endif
