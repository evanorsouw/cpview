
#ifndef _LOR_H_
#define _LOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class lor : public component
	{
	public:
		lor(const lor& rhs) = default;

		lor(wire c1, wire c2) : lor("", { c2, c1 }) {}
		lor(std::string name, wire c1, wire c2) : lor(name, { c2, c1 }) {}
		lor(wire c1, wire c2, wire c3) : lor("", { c3, c2, c1 }) {}
		lor(std::string name, wire c1, wire c2, wire c3) : lor(name, { c3, c2, c1 }) {}
		lor(wire c1, wire c2, wire c3, wire c4) : lor("", { c4, c3, c2, c1 }) {}
		lor(std::string name, wire c1, wire c2, wire c3, wire c4) : lor(name, { c4, c3, c2, c1 }) {}
		lor(sim::system sys, uint32_t ninputs) : lor(sys, "", ninputs) {}
		lor(sim::system sys, std::string name, uint32_t ninputs) : lor(name, sim::vector(sys, ninputs)) {}
		lor(std::initializer_list<wire> inputs) : lor("", inputs) {}
		lor(std::string name, std::initializer_list<wire> inputs) : lor(name, sim::vector(inputs)) {}
		lor(vector inputs) : lor("", inputs) {}
		lor(std::string name, vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lor, name, 1, 0, 1, process())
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

inline std::ostream& operator <<(std::ostream& s, const sim::lor& rhs)
{
	return s << rhs.q();
}

#endif
