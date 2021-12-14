
#ifndef _DFF_H_
#define _DFF_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class dff : public component
	{
	public:
		dff(const dff& rhs) = default;

		dff(sim::system sys) : dff(sys, "", sys.undefined(), sys.undefined()) {}
		dff(sim::system sys, wire clk) : dff(sys, "", clk, sys.undefined()) {}
		dff(sim::system sys, wire clk, wire d) : dff(sys, "", clk, d) {}
		dff(sim::system sys, std::string name, wire clk, wire d) : component(sys, simtype::dff, name, 1, 0, 2, process()) {
			addinputs({ clk,d });
			sys.setwirestate(getoutput(0), wirestate::low(), 0);
			sys.setwirestate(getoutput(1), wirestate::high(), 0);
		}

		dff& setclk(wire clk) { setinput(0, clk); return *this; }
		wire getclk() { return getinput(0); }
		dff& setd(wire d) { setinput(1, d); return *this; }
		wire getd() { return getinput(1); }

		wire q() const { return getoutput(0); }
		wire nq() const { return getoutput(1); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto state = sys->wirestates[comp->outputs[0]];
				auto clk = cachedoutputs[comp->inputs[0]];
				if (clk.isRising())
				{
					auto d = cachedoutputs[comp->inputs[1]];
					if (state.get().transitionCleared() != d.transitionCleared())
					{
						auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
						state.set(d, nextstable);
						sys->wirestates[comp->outputs[1]].set(d.inverted(), nextstable);
					}
				}
				return state.tget();
			};
		}
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::dff& rhs)
{
	std::cout << rhs.getwirestate(rhs.q());
	return s;
}

#endif
