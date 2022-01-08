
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

		lnor(const wire c1, const wire c2) : lnor("", { c2, c1 }) {}
		lnor(const std::string name, const wire c1, const wire c2) : lnor(name, { c2, c1 }) {}
		lnor(const wire c1, const wire c2, const wire c3) : lnor("", { c3, c2, c1 }) {}
		lnor(const std::string name, const wire c1, const wire c2, const wire c3) : lnor(name, { c3, c2, c1 }) {}
		lnor(const wire c1, const wire c2, const wire c3, const wire c4) : lnor("", { c4, c3, c2, c1 }) {}
		lnor(const std::string name, const wire c1, const wire c2, const wire c3, const wire c4) : lnor(name, { c4, c3, c2, c1 }) {}
		lnor(sim::system sys, uint32_t ninputs) : lnor(sys, "", ninputs) {}
		lnor(sim::system sys, const std::string name, uint32_t ninputs) : lnor(name, sim::vector(sys, ninputs)) {}
		lnor(const std::initializer_list<wire> inputs) : lnor("", inputs) {}
		lnor(const std::string name, const std::initializer_list<wire> inputs) : lnor(name, sim::vector(inputs)) {}
		lnor(const vector inputs) : lnor("", inputs) {}
		lnor(const std::string name, const vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lnor, name, 1, 0, 1, process())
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
	return s << rhs.q();
}

#endif
