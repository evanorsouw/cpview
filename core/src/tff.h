
#ifndef _TFF_H_
#define _TFF_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class tff : public component
	{
	public:
		tff(const tff& rhs) = default;

		tff(sim::system sys) : tff(sys, "") {}
		tff(sim::system sys, const std::string name) : tff("", sys.undefined(), sys.undefined()) {}
		tff(const wire clk) : tff("", clk, system(clk.systemstate()).undefined()) {}
		tff(const wire clk, wire t) : tff("", clk, t) {}
		tff(const std::string name, const wire clk, const wire t) : component(clk.systemstate(), simtype::tff, name, 1, 0, 2, process())
		{
			addinputs({ t,clk });
			getsystem().setwirestate(getoutput(0), wirestate::low(), 0);
			getsystem().setwirestate(getoutput(1), wirestate::high(), 0);
		}

		tff& setclk(const wire clk) { setinput(0, clk); return *this; }
		wire getclk() { return getinput(0); }
		tff& sett(const wire d) { setinput(1, d); return *this; }
		wire gett() { return getinput(1); }

		wire q() const { return getoutput(0); }
		wire nq() const { return getoutput(1); }

		operator wire() const { return q(); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto state = sys->wirestates[comp->outputs[0]];
				auto clk = cachedoutputs[comp->inputs[0]];
				if (clk.isRising())
				{
					auto t = cachedoutputs[comp->inputs[1]];
					auto nextstate = state.get();
					if (t.isHigh())
					{
						nextstate = state.get().inverted();
					}
					else if (!t.isLow())
					{
						nextstate = wirestate::undefined();
					}
					if (state.get().logicstate() != nextstate.logicstate())
					{
						auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
						state.set(nextstate, nextstable);
						sys->wirestates[comp->outputs[1]].set(nextstate.inverted(), nextstable);
					}
				}
				return state.tget();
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
