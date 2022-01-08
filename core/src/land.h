
#ifndef _LAND_H_
#define _LAND_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class land : public component
	{
	public:
		land(const land& rhs) = default;

		land(const wire c1, const wire c2) : land("", { c2, c1 }) {}
		land(const std::string name, const wire c1, const wire c2) : land(name, { c2, c1 }) {}
		land(const wire c1, const wire c2, const wire c3) : land("", { c3, c2, c1 }) {}
		land(const std::string name, const wire c1, const wire c2, const wire c3) : land(name, { c3, c2, c1 }) {}
		land(const wire c1, const wire c2, const wire c3, const wire c4) : land("", { c4, c3, c2, c1 }) {}
		land(const std::string name, const wire c1, const wire c2, const wire c3, const wire c4) : land(name, { c4, c3, c2, c1 }) {}
		land(sim::system sys, uint32_t ninputs) : land(sys, "", ninputs) {}
		land(sim::system sys, const std::string name, uint32_t ninputs) : land(name, sim::vector(sys, ninputs)) {}
		land(const std::initializer_list<wire> inputs) : land("", inputs) {}
		land(const std::string name, const std::initializer_list<wire> inputs) : land(name, sim::vector(inputs)) {}
		land(const vector inputs) : land("", inputs) {}
		land(const std::string name, const vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::land, name, 1, 0, 1, process())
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

inline std::ostream& operator <<(std::ostream& s, const sim::land& rhs)
{
	return s << rhs.q();
}

#endif
