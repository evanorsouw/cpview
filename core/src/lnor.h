
#ifndef _LNOR_H_
#define _LNOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class lnor : public component
	{
	public:
		lnor(const lnor& rhs) = default;

		lnor(wire c1, wire c2) : lnor("", { c1, c2 }) {}
		lnor(std::string name, wire c1, wire c2) : lnor(name, { c1, c2 }) {}
		lnor(wire c1, wire c2, wire c3) : lnor("", { c1, c2, c3 }) {}
		lnor(std::string name, wire c1, wire c2, wire c3) : lnor(name, { c1, c2, c3 }) {}
		lnor(wire c1, wire c2, wire c3, wire c4) : lnor("", { c1, c2, c3, c4 }) {}
		lnor(std::string name, wire c1, wire c2, wire c3, wire c4) : lnor(name, { c1, c2, c3, c4 }) {}
		lnor(sim::system sys, uint32_t ninputs) : lnor(sys, "", ninputs) {}
		lnor(sim::system sys, std::string name, uint32_t ninputs) : lnor(name, sim::vector(sys, ninputs)) {}
		lnor(std::initializer_list<wire> inputs) : lnor("", inputs) {}
		lnor(std::string name, std::initializer_list<wire> inputs) : lnor(name, sim::vector(inputs)) {}
		lnor(vector inputs) : lnor("", inputs) {}
		lnor(std::string name, vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lnor, name, 1, 0, 1, process())
		{
			addinputs(inputs);
		}

		wire operator&(const wire & rhs) const { verifySameSystem(rhs); return getoutput() & rhs; }
		wire operator|(const wire & rhs) const { verifySameSystem(rhs); return getoutput() | rhs; }
		wire operator^(const wire & rhs) const { verifySameSystem(rhs); return getoutput() ^ rhs; }
		wire operator!() const { return !getoutput(); }

		wire getinput(uint32_t idx) const { return component::getinput(idx); }

		wire getoutput() const { return *this; }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto newstate = cachedoutputs[comp->inputs[0]];
				for (auto i = 1u; i < comp->inputs.size(); i++)
				{
					newstate = newstate.ored(cachedoutputs[comp->inputs[i]]);
				}
				newstate = newstate.inverted();
				auto state = sys->wirestates[comp->outputs[0]];
				if (state.get().transitionCleared() != newstate.transitionCleared())
				{
					auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
					state.set(newstate, nextstable);
				}
				return state.tget();
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::lnor& rhs)
{
	return s << rhs.getoutput();
}

#endif
