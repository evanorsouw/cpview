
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

		lor(const wire c1, const wire c2) : lor("", { c2, c1 }) {}
		lor(const std::string name, const wire c1, const wire c2) : lor(name, { c2, c1 }) {}
		lor(const wire c1, const wire c2, const wire c3) : lor("", { c3, c2, c1 }) {}
		lor(const std::string name, const wire c1, const wire c2, const wire c3) : lor(name, { c3, c2, c1 }) {}
		lor(const wire c1, const wire c2, const wire c3, const wire c4) : lor("", { c4, c3, c2, c1 }) {}
		lor(const std::string name, const wire c1, const wire c2, const wire c3, const wire c4) : lor(name, { c4, c3, c2, c1 }) {}
		lor(sim::system sys, uint32_t ninputs) : lor(sys, "", ninputs) {}
		lor(sim::system sys, const std::string name, uint32_t ninputs) : lor(name, sim::vector(sys, ninputs)) {}
		lor(const std::initializer_list<wire> inputs) : lor("", inputs) {}
		lor(const std::string name, const std::initializer_list<wire> inputs) : lor(name, sim::vector(inputs)) {}
		lor(const vector inputs) : lor("", inputs) {}
		lor(const std::string name, const vector inputs) : component(getSystemAndThrowIfEmpty(inputs), simtype::lor, name, 1, 0, 1, process())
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
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp)
			{
				auto newstate = sys->wirestates[comp->inputs[0]].get();
				for (auto i = 1u; i < comp->inputs.size(); i++)
				{
					newstate = newstate.ored(sys->wirestates[comp->inputs[i]].get());
				}
				auto state = sys->wirestates[comp->outputs[0]];
				if (state.get().transitionCleared() != newstate.transitionCleared())
				{
					auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
					state.set(newstate, nextstable);
				}
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::lor& rhs)
{
	return s << rhs.q();
}

#endif
