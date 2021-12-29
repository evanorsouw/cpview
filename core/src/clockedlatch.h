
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
		clockedlatch(system sys, std::string name, uint32_t n) : clockedlatch(name, n, sys.undefined()) {}
		clockedlatch(uint32_t n, wire clk) : clockedlatch("", n, clk) {}
		clockedlatch(std::string name, uint32_t n, wire clk) : clockedlatch(name, sim::vector(clk.systemstate(), n), clk) {}
		clockedlatch(vector inputs) : clockedlatch("", inputs) {}
		clockedlatch(std::string name, vector inputs) : clockedlatch(name, inputs, inputs.getsystem().undefined()) {}
		clockedlatch(vector inputs, wire clk) : clockedlatch("", inputs, clk) {}
		clockedlatch(std::string name, vector inputs, wire clk) 
			: component(clk.systemstate(), simtype::latch, name, 1, inputs.size() + 1, inputs.size(), process()) 
		{ 
			verifySameSystem(clk.systemstate(), inputs.getsystem());
			setclock(clk); 
			setin(inputs);
		}

		clockedlatch &operator =(const vector& rhs) { return setin(rhs); };

		clockedlatch& setin(vector inputs) 
		{
			if (inputs.size() != getnoutputs())
				throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
			for (int i = 0; i < inputs.size(); i++)
			{
				verifySameSystem(inputs[i]);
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
