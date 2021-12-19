
#ifndef _CLOCKEDLATCH_H_
#define _CLOCKEDLATCH_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class clockedlatch : public component
	{
	public:
		clockedlatch(const clockedlatch& rhs) = default;
		clockedlatch(system sys, uint32_t n) : clockedlatch(sys, "", n) {}
		clockedlatch(system sys, std::string name, uint32_t n) : clockedlatch(sys, name, n, sys.undefined()) {}
		clockedlatch(system sys, uint32_t n, wire clk) : clockedlatch(sys, "", n, clk) {}
		clockedlatch(system sys, std::string name, uint32_t n, wire clk) : component(sys, simtype::latch, name, 1, n + 1, n, process()) { setclock(clk); }
		clockedlatch(system sys, vector inputs) : clockedlatch(sys, "", inputs) {}
		clockedlatch(system sys, std::string name, vector inputs) : clockedlatch(sys, name, inputs, sys.undefined()) {}
		clockedlatch(system sys, vector inputs, wire clk) : clockedlatch(sys, "", inputs, clk) {}
		clockedlatch(system sys, std::string name, vector inputs, wire clk) : clockedlatch(sys, name, inputs.size(), clk) { setin(inputs); }

		clockedlatch& setin(vector inputs) 
		{
			if (inputs.size() != getnoutputs())
				throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
			for (int i = 0; i < inputs.size(); i++)
			{
				setinput(i + 1, inputs[i]);
			}
			return *this;
		}
		vector getin() const { return getinputvector(1, getnoutputs()); }
		clockedlatch& setclock(wire clk)
		{
			setinput(0, clk);
			return *this;
		}
		wire getclock() const { return getinput(0); }

		vector q() const { return getoutputvector(0, getnoutputs()); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto nextstable = wallclock::max();
				if (cachedoutputs[comp->inputs[0]].isRising())
				{
					nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
					for (auto i = 0u; i < comp->outputs.size(); i++)
					{
						auto state = sys->wirestates[comp->outputs[i]];
						auto nextstate = cachedoutputs[comp->inputs[i + 1]];
						if (state.get().logicstate() != nextstate.logicstate())
						{
							state.set(nextstate, nextstable);
						}
					}
				}
				return nextstable;
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::clockedlatch& rhs)
{
	s << rhs.q();
	return s;
}

#endif
