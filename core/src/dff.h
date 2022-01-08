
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

		dff(sim::system sys) : dff(sys, "") {}
		dff(sim::system sys, const std::string name) : dff(name, sys.undefined(), sys.undefined()) {}
		dff(const wire clk) : dff("", clk) {}
		dff(const std::string name, const wire clk) : dff("", clk, sim::system(clk.systemstate()).undefined()) {}
		dff(const wire clk, const wire d) : dff("", clk, d) {}
		dff(const std::string name, const wire clk, const wire d) : component(clk.systemstate(), simtype::dff, name, 1, 0, 2, process())
		{
			verifySameSystem(clk, d);
			addinputs({ d,clk });
			sim::system sys(clk.systemstate());
			sys.setwirestate(getoutput(0), wirestate::low(), 0);
			sys.setwirestate(getoutput(1), wirestate::high(), 0);
		}

		dff& setclk(const wire clk) { setinput(0, clk); return *this; }
		wire getclk() { return getinput(0); }
		dff& setd(const wire d) { setinput(1, d); return *this; }
		wire getd() { return getinput(1); }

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
					auto d = cachedoutputs[comp->inputs[1]];
					if (state.get().logicstate() != d.logicstate())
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
	s << rhs.q();
	return s;
}

#endif
