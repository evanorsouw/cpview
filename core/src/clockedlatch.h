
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
		clockedlatch(system sys, const std::string name, uint32_t n) : clockedlatch(name, n, sys.undefined()) {}
		clockedlatch(uint32_t n, const wire clk) : clockedlatch("", n, clk) {}
		clockedlatch(const std::string name, uint32_t n, const wire clk) : clockedlatch(name, sim::vector(clk.systemstate(), n), clk) {}
		clockedlatch(const vector inputs) : clockedlatch("", inputs) {}
		clockedlatch(const std::string name, const vector inputs) : clockedlatch(name, inputs, inputs.getsystem().undefined()) {}
		clockedlatch(const vector inputs, const wire clk) : clockedlatch("", inputs, clk) {}
		clockedlatch(const std::string name, const vector inputs, const wire clk)
			: component(clk.systemstate(), simtype::latch, name, 1, inputs.size() + 1, inputs.size(), process()) 
		{ 
			verifySameSystem(clk.systemstate(), inputs.getsystem());
			setclock(clk); 
			setin(inputs);
		}

		clockedlatch &operator =(const vector& rhs) { return setin(rhs); };

		clockedlatch& setin(const vector inputs) { setinputs(1, inputs); return *this; }
		vector getin() const { return getinputvector(1, getnoutputs()); }

		clockedlatch& setclock(const wire clk) { setinput(0, clk); return *this; }
		wire getclock() const { return getinput(0); }

		operator vector() const { return q(); }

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
	return s << rhs.q();
}

#endif
