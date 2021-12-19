
#ifndef _MUX_H_
#define _MUX_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class mux : public component
	{
	public:
		mux(const mux& rhs) = default;

		mux(sim::system sys, uint32_t n, uint32_t nselector) : mux(sys, "", n, nselector) {}
		mux(sim::system sys, std::string name, uint32_t n, uint32_t nselector) : component(sys, simtype::mux, name, 1, nselector + (n << nselector), n, process()) 
		{ 
			setconfig(0, nselector);
		}

		mux& setin(uint32_t idx, vector inputs) 
		{
			if (inputs.size() != n())
				throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
			for (auto i=0u; i<n(); ++i)
			{
				setinput(nselector() + idx * n() + i, inputs[i]);
			}
			return *this;
		}
		vector getin(uint32_t idx) const { return getinputvector(idx * n(), n()); }
		mux& setsel(vector selector)
		{
			if (selector.size() != nselector())
				throw std::invalid_argument("selector size='" + std::to_string(selector.size()) + "' does not match excepted size='" + std::to_string(nselector()) + "'");
			for (auto i = 0u; i < nselector(); ++i)
			{
				setinput(i, selector[i]);
			}
			return *this;
		}
		vector getsel() const { return getinputvector(0, nselector()); }

		vector q() const { return getoutputvector(0, getnoutputs()); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				uint32_t sel = 0;
				for (auto i=0u; i < comp->config0; i++)
				{
					auto state = cachedoutputs[comp->inputs[i]];
					if (state.isUndefined())
					{
						sel = -1;
						break;
					}
					sel = sel * 2 + state.logicstate();
				}
				auto idx = comp->config0 + sel * comp->outputs.size();
				auto componentstable = wallclock::max();
				auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
				for (int i = comp->outputs.size(); i-- > 0; )
				{
					auto nextstate = sel == -1 ? wirestate::undefined() : cachedoutputs[comp->inputs[idx + i]];
					auto state = sys->wirestates[comp->outputs[i]];
					if (state.get().logicstate() != nextstate.logicstate())
					{
						state.set(nextstate, nextstable);
						componentstable = nextstable;
					}
				}
				return nextstable;
			};
		}

		uint32_t nselector() const { return getconfig(0); }
		uint32_t n() const { return getnoutputs(); }
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::mux& rhs)
{
	auto q = rhs.q();
	for (auto i = 0; i < rhs.getnoutputs(); i++)
	{
		s << rhs.getwirestate(q[i]);
	}
	return s;
}

#endif
