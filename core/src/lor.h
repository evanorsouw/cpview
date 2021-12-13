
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

		lor(sim::system sys, wire c1, wire c2) : lor(sys, "", { c1, c2 }) {}
		lor(sim::system sys, std::string name, wire c1, wire c2) : lor(sys, name, { c1, c2 }) {}
		lor(sim::system sys, wire c1, wire c2, wire c3) : lor(sys, "", { c1, c2, c3 }) {}
		lor(sim::system sys, std::string name, wire c1, wire c2, wire c3) : lor(sys, name, { c1, c2, c3 }) {}
		lor(sim::system sys, wire c1, wire c2, wire c3, wire c4) : lor(sys, "", { c1, c2, c3, c4 }) {}
		lor(sim::system sys, std::string name, wire c1, wire c2, wire c3, wire c4) : lor(sys, name, { c1, c2, c3, c4 }) {}
		lor(sim::system sys, int ninputs) : lor(sys, "", ninputs) {}

		lor(sim::system sys, uint32_t ninputs) : component(sys, simtype::lor, "", 1, ninputs, 1, process()) {}
		lor(sim::system sys, std::string name, uint32_t ninputs) : component(sys, simtype::lor, name, 1, ninputs, 1, process()) {}
		lor(sim::system sys, std::initializer_list<wire> inputs) : component(sys, simtype::lor, "", 1, 0, 1, process()) { addinputs(inputs); }
		lor(sim::system sys, std::string name, std::initializer_list<wire> inputs) : component(sys, simtype::lor, name, 1, 0, 1, process()) { addinputs(inputs); }
		lor(sim::system sys, vector inputs) : component(sys, simtype::lor, "", 1, 0, 1, process()) { addinputs(inputs); }
		lor(sim::system sys, std::string name, vector inputs) : component(sys, simtype::lor, name, 1, 0, 1, process()) { addinputs(inputs); }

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
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
