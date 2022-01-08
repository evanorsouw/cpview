
#ifndef _LNAND_H_
#define _LNAND_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class lnand : public component
	{
	public:
		lnand(const lnand& rhs) = default;

		lnand(const wire c1, const wire c2) : lnand("", { c2, c1 }) {}
		lnand(const std::string name, const wire c1, const wire c2) : lnand(name, { c2, c1 }) {}
		lnand(const wire c1, const wire c2, const wire c3) : lnand("", { c3, c2, c1 }) {}
		lnand(const std::string name, const wire c1, const wire c2, const wire c3) : lnand(name, { c3, c2, c1 }) {}
		lnand(const wire c1, const wire c2, const wire c3, const wire c4) : lnand("", { c4, c3, c2, c1 }) {}
		lnand(const std::string name, const wire c1, const wire c2, const wire c3, const wire c4) : lnand(name, { c4, c3, c2, c1 }) {}
		lnand(sim::system sys, uint32_t ninputs) : lnand(sys, "", ninputs) {}
		lnand(sim::system sys, const std::string name, uint32_t ninputs) : lnand(name, sim::vector(sys, ninputs)) {}
		lnand(const std::initializer_list<wire> inputs) : lnand("", inputs) {}
		lnand(const std::string name, const std::initializer_list<wire> inputs) : lnand(name, sim::vector(inputs)) {}
		lnand(const vector inputs) : lnand("", inputs) {}
		lnand(const std::string name, const vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lnand, name, 1, 0, 1, process())
		{ 
			addinputs(inputs);
		}

		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return q() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return q() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return q() ^ rhs; }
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
					newstate = newstate.anded(cachedoutputs[comp->inputs[i]]);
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

inline std::ostream& operator <<(std::ostream& s, const sim::lnand& rhs)
{
	return s << rhs.q();
}

#endif
