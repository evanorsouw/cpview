
#ifndef _GATEDLATCH_H_
#define _GATEDLATCH_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class gatedlatch : public component
	{
	public:
		gatedlatch(const gatedlatch& rhs) = default;
		gatedlatch(system sys, uint32_t n) : gatedlatch(sys, "", n) {}
		gatedlatch(system sys, const std::string name, uint32_t n) : gatedlatch(name, n, sys.undefined()) {}
		gatedlatch(uint32_t n, const wire enable) : gatedlatch("", n, enable) {}
		gatedlatch(const std::string name, uint32_t n, const wire enable) : gatedlatch(name, sim::vector(enable.systemstate(), n), enable) {}
		gatedlatch(const vector inputs) : gatedlatch("", inputs, inputs.getsystem().undefined()) {}
		gatedlatch(const std::string name, const vector inputs) : gatedlatch(name, inputs, inputs.getsystem().undefined()) {}
		gatedlatch(const vector inputs, const wire enable) : gatedlatch("", inputs, enable) {}
		gatedlatch(const std::string name, const vector inputs, const wire enable)
			: component(enable.systemstate(), simtype::latch, name, 1, inputs.size() + 1, inputs.size(), process()) 
		{ 
			setenable(enable);
			setin(inputs); 
		}

		gatedlatch& operator =(const vector& rhs) { return setin(rhs); };

		gatedlatch& setin(const vector inputs)
		{
			if (inputs.size() != getnoutputs())
				throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
			for (auto i = 0u; i < inputs.size(); i++)
			{
				verifySameSystem(inputs[i]);
				setinput(i + 1, inputs[i]);
			}
			return *this;
		}
		vector getin() const { return getinputvector(1, getnoutputs()); }
		gatedlatch& setenable(const wire enable)
		{
			setinput(0, enable);
			return *this;
		}
		wire getenable() const { return getinput(0); }

		vector q() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return q(); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto nextstable = wallclock::max();
				if (cachedoutputs[comp->inputs[0]].isHigh())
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

inline std::ostream& operator <<(std::ostream& s, const sim::gatedlatch& rhs)
{
	s << rhs.q();
	return s;
}

#endif
