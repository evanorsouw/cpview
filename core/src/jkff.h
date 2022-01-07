
#ifndef _JKFF_H_
#define _JKFF_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class jkff : public component
	{
	public:
		jkff(const jkff& rhs) = default;

		jkff(system sys) : jkff(sys, "") {}
		jkff(system sys, std::string name) : jkff("", sys.undefined(), sys.undefined(), sys.undefined()) {}
		jkff(wire clk) : jkff("", clk) {}
		jkff(std::string name, wire clk) : jkff(name, clk, system(clk.systemstate()).undefined(), system(clk.systemstate()).undefined()) {}
		jkff(wire clk, wire j, wire k) : jkff("", clk, j, k) {}
		jkff(std::string name, wire clk, wire j, wire k) 
			: component(clk.systemstate(), simtype::jkff, name, 1, 0, 2, process()) 
		{
			addinputs({ k,j,clk });
			getsystem().setwirestate(getoutput(0), wirestate::low(), 0);
			getsystem().setwirestate(getoutput(1), wirestate::high(), 0);
		}

		jkff& setclk(wire clk) { setinput(0, clk); return *this; }
		wire getclk() { return getinput(0); }
		jkff& setj(wire j) { setinput(1, j); return *this; }
		wire getj() { return getinput(1); }
		jkff& setk(wire k) { setinput(2, k); return *this; }
		wire getk() { return getinput(2); }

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
					auto j = cachedoutputs[comp->inputs[1]];
					auto k = cachedoutputs[comp->inputs[2]];
					wirestate nextstate = wirestate::undefined();
					if (j.isHigh())
					{
						if (k.isHigh())
							nextstate = state.get().inverted();
						else if (k.isLow())
							nextstate = wirestate::high();
					}
					else if (j.isLow())
					{
						if (k.isHigh())
							nextstate = wirestate::low();
						else if (k.isLow())
							nextstate = state.get();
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

inline std::ostream& operator <<(std::ostream& s, const sim::jkff& rhs)
{
	s << rhs.q();
	return s;
}

#endif
