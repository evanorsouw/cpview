
#ifndef _LXOR_H_
#define _LXOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class lxor : public component
	{
	public:
		lxor(const lxor& rhs) = default;

		lxor(system sys, wire c1, wire c2) : lxor(sys, "", { c1, c2 }) {}
		lxor(system sys, std::string name, wire c1, wire c2) : lxor(sys, name, { c1, c2 }) {}
		lxor(system sys, wire c1, wire c2, wire c3) : lxor(sys, "", { c1, c2, c3 }) {}
		lxor(system sys, std::string name, wire c1, wire c2, wire c3) : lxor(sys, name, { c1, c2, c3 }) {}
		lxor(system sys, wire c1, wire c2, wire c3, wire c4) : lxor(sys, "", { c1, c2, c3, c4 }) {}
		lxor(system sys, std::string name, wire c1, wire c2, wire c3, wire c4) : lxor(sys, name, { c1, c2, c3, c4 }) {}
		lxor(system sys, int ninputs) : lxor(sys, "", ninputs) {}
			 
		lxor(system sys, uint32_t ninputs) : component(sys, simtype::lxor, "", 1, ninputs, 1, process()) {}
		lxor(system sys, std::string name, uint32_t ninputs) : component(sys, simtype::lxor, name, 1, ninputs, 1, process()) {}
		lxor(system sys, std::initializer_list<wire> inputs) : component(sys, simtype::lxor, "", 1, 0, 1, process()) { addinputs(inputs); }
		lxor(system sys, std::string name, std::initializer_list<wire> inputs) : component(sys, simtype::lxor, name, 1, 0, 1, process()) { addinputs(inputs); }
		lxor(system sys, vector inputs) : component(sys, simtype::lxor, "", 1, 0, 1, process()) { addinputs(inputs); }
		lxor(system sys, std::string name, vector inputs) : component(sys, simtype::lxor, name, 1, 0, 1, process()) { addinputs(inputs); }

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
					newstate = newstate.xored(cachedoutputs[comp->inputs[i]]);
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

inline std::ostream& operator <<(std::ostream& s, const sim::lxor& rhs)
{
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
