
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
		gatedlatch(system sys, const std::string name, uint32_t n) : gatedlatch(name, n, sys.undefined(), sys.undefined()) {}
		gatedlatch(uint32_t n, const wire enable, const wire reset) : gatedlatch("", n, enable, reset) {}
		gatedlatch(const std::string name, uint32_t n, const wire enable, const wire reset) : gatedlatch(name, sim::vector(enable.systemstate(), n), enable, reset) {}
		gatedlatch(const vector inputs) : gatedlatch("", inputs, inputs.getsystem().undefined(), inputs.getsystem().undefined()) {}
		gatedlatch(const std::string name, const vector inputs) : gatedlatch(name, inputs, inputs.getsystem().undefined(), inputs.getsystem().undefined()) {}
		gatedlatch(const vector inputs, const wire enable, const wire reset) : gatedlatch("", inputs, enable, reset) {}
		gatedlatch(const std::string name, const vector inputs, const wire enable, const wire reset)
			: component(enable.systemstate(), simtype::latch, name, 1, inputs.size() + 2, inputs.size(), process()) 
		{ 
			setreset(reset);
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
				setinput(i + 2, inputs[i]);
			}
			return *this;
		}
		vector getin() const { return getinputvector(2, getnoutputs()); }
		gatedlatch& setenable(const wire enable)
		{
			setinput(0, enable);
			return *this;
		}
		wire getenable() const { return getinput(0); }
		gatedlatch& setreset(const wire &reset)
		{
			setinput(1, reset);
			return *this;
		}
		wire getreset() const { return getinput(1); }

		vector q() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return q(); }

	private:
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp)
			{
				auto newstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
				auto &enable = sys->wirestates[comp->inputs[0]].get();
				auto &reset =  sys->wirestates[comp->inputs[1]].get();
				if (enable.isUndefined() || reset.isUndefined())
				{
					auto nextstate = wirestate::undefined();
					for (auto i = 0u; i < comp->outputs.size(); i++)
					{
						auto state = sys->wirestates[comp->outputs[i]];
						if (state.get().logicstate() != nextstate.logicstate())
						{
							state.set(nextstate, newstable);
						}
					}
				}
				else if (reset.isHigh())
				{
					auto nextstate = wirestate::low();
					for (auto i = 0u; i < comp->outputs.size(); i++)
					{
						auto state = sys->wirestates[comp->outputs[i]];
						if (state.get().logicstate() != nextstate.logicstate())
						{
							state.set(nextstate, newstable);
						}
					}
				}
				else if (enable.isHigh())
				{
					for (auto i = 0u; i < comp->outputs.size(); i++)
					{
						auto state = sys->wirestates[comp->outputs[i]];
						auto nextstate = sys->wirestates[comp->inputs[i + 2]].get();
						if (state.get().logicstate() != nextstate.logicstate())
						{
							state.set(nextstate, newstable);
						}
					}
				}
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
