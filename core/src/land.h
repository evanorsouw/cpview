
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

		land(sim::system sys, wire c1, wire c2) : land(sys, "", { c1, c2 }) {}
		land(sim::system sys, std::string name, wire c1, wire c2) : land(sys, name, { c1, c2 }) {}
		land(sim::system sys, wire c1, wire c2, wire c3) : land(sys, "", { c1, c2, c3 }) {}
		land(sim::system sys, std::string name, wire c1, wire c2, wire c3) : land(sys, name, { c1, c2, c3 }) {}
		land(sim::system sys, wire c1, wire c2, wire c3, wire c4) : land(sys, "", { c1, c2, c3, c4 }) {}
		land(sim::system sys, std::string name, wire c1, wire c2, wire c3, wire c4) : land(sys, name, { c1, c2, c3, c4 }) {}
		land(sim::system sys, int ninputs) : land(sys, "", ninputs) {}
			 
		land(sim::system sys, uint32_t ninputs) : component(sys, simtype::land, "", 1, ninputs, 1, process()) {}
		land(sim::system sys, std::string name, uint32_t ninputs) : component(sys, simtype::land, name, 1, ninputs, 1, process()) {}
		land(sim::system sys, std::initializer_list<wire> inputs) : component(sys, simtype::land, "", 1, 0, 1, process()) { addinputs(inputs); }
		land(sim::system sys, std::string name, std::initializer_list<wire> inputs) : component(sys, simtype::land, name, 1, 0, 1, process()) { addinputs(inputs); }
		land(sim::system sys, vector inputs) : component(sys, simtype::land, "", 1, 0, 1, process()) { addinputs(inputs); }
		land(sim::system sys, std::string name, vector inputs) : component(sys, simtype::land, name, 1, 0, 1, process()) { addinputs(inputs); }

		wire operator&(const wire& rhs) const { return out() & rhs; }
		wire operator|(const wire& rhs) const { return out() | rhs; }
		wire operator^(const wire& rhs) const { return out() ^ rhs; }
		wire operator!() const { return !out(); }

		wire out() const { return *this; }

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
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
