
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

		lxor(const wire c1, const wire c2) : lxor("", { c2, c1 }) {}
		lxor(const std::string name, const wire c1, const wire c2) : lxor(name, { c2, c1 }) {}
		lxor(const wire c1, const wire c2, const wire c3) : lxor("", { c3, c2, c1 }) {}
		lxor(const std::string name, const wire c1, const wire c2, const wire c3) : lxor(name, { c3, c2, c1 }) {}
		lxor(const wire c1, const wire c2, const wire c3, const wire c4) : lxor("", { c4, c3, c2, c1 }) {}
		lxor(const std::string name, const wire c1, const wire c2, const wire c3, const wire c4) : lxor(name, { c4, c3, c2, c1 }) {}
		lxor(sim::system sys, uint32_t ninputs) : lxor(sys, "", ninputs) {}
		lxor(sim::system sys, const std::string name, uint32_t ninputs) : lxor(name, sim::vector(sys, ninputs)) {}
		lxor(const std::initializer_list<wire> inputs) : lxor("", inputs) {}
		lxor(const std::string name, const std::initializer_list<wire> inputs) : lxor(name, sim::vector(inputs)) {}
		lxor(const vector inputs) : lxor("", inputs) {}
		lxor(const std::string name, const vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lxor, name, 1, 0, 1, process())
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
	return s << rhs.q();
}

#endif
