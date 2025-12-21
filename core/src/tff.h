
#ifndef _TFF_H_
#define _TFF_H_

#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	/* @brief class that represents a T-flipflop.
	 * https://en.wikipedia.org/wiki/Flip-flop_(electronics)
	 */
	class tff : public component
	{
	public:
		/* @brief copy constructor */
		tff(const tff& rhs) = default;

		/* @brief construct instance for a system 
		 * @param sys the system this device is part of
		 */
		explicit tff(const system& sys) : tff(sys, "") {}

		/* @brief construct an instance for a clock system with a name
		 * @param sys the system this device is part of
		 * @param name the symbolic name of this instance for reporting purposes
		 */
		tff(const system& sys, const std::string& name) : tff(name, sys.undefined(), sys.undefined()) {}

		/* @brief construct a instance from a clock input
		 * @param clk the wire to use a clock signal
		 */
		explicit tff(const wire& clk) : tff("", clk, clk.getsystem().undefined()) {}

		/* @brief construct an instance from a clock input
		 * @param clk the wire to use a clock signal
		 * @param t the wire representing the T signal
		 */
		tff(const wire& clk, const wire& t) : tff("", clk, t) {}

		/* @brief construct a named instance from a clock input
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param clk the wire to use a clock signal
		 * @param t the wire representing the T signal
		 */
		tff(const std::string& name, const wire& clk, const wire& t)
			: component(clk.getsystem(), name, 1, 0, 2, false, process())
		{
			addinputs({ t,clk });
			getsystem().setwirestate(getoutput(0), wirestate::low(), 0);
			getsystem().setwirestate(getoutput(1), wirestate::high(), 0);
		}

		/* @brief set the wire that is used as clock
		 * @param clk the wire to use a clock signal
		 */
		tff& setclk(const wire& clk) { setinput(0, clk); return *this; }

		/* @return the wire used as clock signal */
		wire getclk() { return getinput(0); }

		/* @brief set the wire that is used as T input
		 * @param t the wire to use a T signal
		 */
		tff& sett(const wire& t) { setinput(1, t); return *this; }

		/* @return the wire used as T input */
		wire gett() { return getinput(1); }

		/* @return the wire used as output */
		wire q() const { return getoutput(0); }

		/* @return the wire used as inverted output */
		wire nq() const { return getoutput(1); }

		operator wire() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
			{
				auto state = sys->wirestates[comp->outputs[0]];
				auto clk = sys->wirestates[comp->inputs[0]].get();
				if (clk.isRising())
				{
					auto t = sys->wirestates[comp->inputs[1]].get();
					auto nextstate = state.get();
					if (t.isLogicHigh())
					{
						nextstate = state.get().inverted();
					}
					else if (!t.isLogicLow())
					{
						nextstate = wirestate::undefined();
					}
					if (state.get().logicstate() != nextstate.logicstate())
					{
						auto nextstable = sys->now + comp->latency + rand() % sys->fluctuation;
						state.set(nextstate, nextstable);
						sys->wirestates[comp->outputs[1]].set(nextstate.inverted(), nextstable);
					}
				}
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::tff& rhs)
{
	s << rhs.q();
	return s;
}

#endif
