
#ifndef _LXNOR_H_
#define _LXNOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class lxnor : public component
	{
	public:
		lxnor(const lxnor& rhs) = default;

		lxnor(wire c1, wire c2) : lxnor("", { c1, c2 }) {}
		lxnor(std::string name, wire c1, wire c2) : lxnor(name, { c1, c2 }) {}
		lxnor(wire c1, wire c2, wire c3) : lxnor("", { c1, c2, c3 }) {}
		lxnor(std::string name, wire c1, wire c2, wire c3) : lxnor(name, { c1, c2, c3 }) {}
		lxnor(wire c1, wire c2, wire c3, wire c4) : lxnor("", { c1, c2, c3, c4 }) {}
		lxnor(std::string name, wire c1, wire c2, wire c3, wire c4) : lxnor(name, { c1, c2, c3, c4 }) {}
		lxnor(sim::system sys, uint32_t ninputs) : lxnor(sys, "", ninputs) {}
		lxnor(sim::system sys, std::string name, uint32_t ninputs) : lxnor(name, sim::vector(sys, ninputs)) {}
		lxnor(std::initializer_list<wire> inputs) : lxnor("", inputs) {}
		lxnor(std::string name, std::initializer_list<wire> inputs) : lxnor(name, sim::vector(inputs)) {}
		lxnor(vector inputs) : lxnor("", inputs) {}
		lxnor(std::string name, vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lxnor, name, 1, 0, 1, process())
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
					newstate = newstate.xored(cachedoutputs[comp->inputs[i]]);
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

inline std::ostream& operator <<(std::ostream& s, const sim::lxnor& rhs)
{
	return s << rhs.getoutput();
}

#endif
