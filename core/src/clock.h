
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
			sys.setwirestate(getoutput(0), wirestate::low(), 0);
		}

		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return out() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return out() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return out() ^ rhs; }
		wire operator!() const { return !out(); }

		operator wire() const { return out(); }

		wire out() const { return getoutput(0); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto ticksinside = sys->now.ticks() % comp->latency;
				auto phase = (ticksinside >= comp->latency / 2);
				auto nextstate = phase == 0 ? wirestate::low() : wirestate::high();
				auto state = sys->wirestates[comp->outputs[0]];
				auto nextstable = sys->now - ticksinside + (phase == 0 ? comp->latency / 2 : comp->latency);
				if (state.get().logicstate() != nextstate.logicstate())
				{
					state.set(nextstate, 0);
				}
				return nextstable;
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
