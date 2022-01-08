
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

		lxnor(const wire c1, const wire c2) : lxnor("", { c2, c1 }) {}
		lxnor(const std::string name, const wire c1, const wire c2) : lxnor(name, { c2, c1 }) {}
		lxnor(const wire c1, const wire c2, const wire c3) : lxnor("", { c3, c2, c1 }) {}
		lxnor(const std::string name, const wire c1, const wire c2, const wire c3) : lxnor(name, { c3, c2, c1 }) {}
		lxnor(const wire c1, const wire c2, const wire c3, const wire c4) : lxnor("", { c4, c3, c2, c1 }) {}
		lxnor(const std::string name, const wire c1, const wire c2, const wire c3, const wire c4) : lxnor(name, { c4, c3, c2, c1 }) {}
		lxnor(sim::system sys, uint32_t ninputs) : lxnor(sys, "", ninputs) {}
		lxnor(sim::system sys, const std::string name, uint32_t ninputs) : lxnor(name, sim::vector(sys, ninputs)) {}
		lxnor(const std::initializer_list<wire> inputs) : lxnor("", inputs) {}
		lxnor(const std::string name, const std::initializer_list<wire> inputs) : lxnor(name, sim::vector(inputs)) {}
		lxnor(const vector inputs) : lxnor("", inputs) {}
		lxnor(const std::string name, const vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lxnor, name, 1, 0, 1, process())
		{
			addinputs(inputs);
		}

		wire operator&(const wire & rhs) const { verifySameSystem(rhs); return q() & rhs; }
		wire operator|(const wire & rhs) const { verifySameSystem(rhs); return q() | rhs; }
		wire operator^(const wire & rhs) const { verifySameSystem(rhs); return q() ^ rhs; }
		wire operator!() const { return !q(); }

		wire getinput(uint32_t idx) const { return component::getinput(idx); }

		wire q() const { return getoutput(0); }

		operator wire() const { return q(); }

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
	return s << rhs.q();
}

#endif
