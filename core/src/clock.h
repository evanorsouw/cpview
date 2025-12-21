
#ifndef _CLOCK_H_
#define _CLOCK_H_

#include <iostream>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	/* @brief represents a clock whos output toggles periodically
	 * based on its interval. As example an interval of 100 will
	 * means a clock-cycle every 100 ticks, 50 low, 50 high.
	 * An uneven clock count with result in high state that is
	 * 1 tick longer than the low state.
	 */
	class clock : public component
	{
	public:
		/* @brief copy constructor */
		clock(const clock& rhs) = default;

		/* @brief construct instance for a system
		 * @param sys the system this device is part of
		 * @param interval the nmber of clock ticks per clock cycle.
		 */
		clock(system &sys, uint32_t interval) : clock(sys, "", interval) {}

		/* @brief construct instance for a system and interval with a name
		 * @param sys the system this device is part of
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param interval the nmber of clock ticks per clock cycle.
		 */
		clock(system &sys, const std::string &name, uint32_t interval);

		/* @brief create a wire that represent the AND of the clock output
		 * and an aribtrary signal. Can conveniently be used to create and
		 * gated clock.
		 * @param rhs the signal to AND the clock with
		 * @returns the ANDed output
		 */
		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return out() & rhs; }

		/* @brief create a wire that represent the OR of the clock output
		 * and an aribtrary signal.
		 * @param rhs the signal to OR the clock with
		 * @returns the ORed output
		 */
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return out() | rhs; }

		/* @brief create a wire that represent the XOR of the clock output
		 * and an aribtrary signal.
		 * @param rhs the signal to XOR the clock with
		 * @returns the XORed output
		 */
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return out() ^ rhs; }
		wire operator!() const { return !out(); }

		/* @return the clock output */
		operator wire() const { return out(); }

		wire out() const { return getoutput(0); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::clock& rhs)
{
	s << rhs.out().state();
	return s;
}

#endif
