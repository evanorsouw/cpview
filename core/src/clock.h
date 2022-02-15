
#ifndef _CLOCK_H_
#define _CLOCK_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class clock : public component
	{
	public:
		clock(const clock& rhs) = default;

		clock(sim::system sys, uint32_t interval) : clock(sys, "", interval) {}
		clock(sim::system sys, std::string name, uint32_t interval) : component(sys, simtype::clock, name, std::max(2u, interval), 0, 1, process()) {
			sys.setwirestate(getoutput(0), wirestate::low());
		}

		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return out() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return out() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return out() ^ rhs; }
		wire operator!() const { return !out(); }

		operator wire() const { return out(); }

		wire out() const { return getoutput(0); }

	private:
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp)
			{
				auto ticksinside = sys->now.ticks() % comp->latency;
				auto phase = (ticksinside >= (comp->latency / 2));
				auto nextstate = phase ? wirestate::low() : wirestate::high();
				auto state = sys->wirestates[comp->outputs[0]];
				if (state.get().logicstate() != nextstate.logicstate())
				{
					auto nextstable = (sys->now - ticksinside) + (phase ? comp->latency : comp->latency / 2);
					state.set(nextstate, nextstable);
				}
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::clock& rhs)
{
	s << rhs.out().state();
	return s;
}

#endif
