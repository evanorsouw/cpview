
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

	class nor : public component
	{
	public:
		nor(const nor& rhs) = default;

		nor(const wire& c1, const wire& c2) : nor("", { c2, c1 }) {}
		nor(const std::string& name, const wire& c1, const wire& c2) : nor(name, { c2, c1 }) {}
		nor(const wire& c1, const wire& c2, const wire& c3) : nor("", { c3, c2, c1 }) {}
		nor(const std::string& name, const wire& c1, const wire& c2, const wire& c3) : nor(name, { c3, c2, c1 }) {}
		nor(const wire& c1, const wire& c2, const wire& c3, const wire& c4) : nor("", { c4, c3, c2, c1 }) {}
		nor(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4) : nor(name, { c4, c3, c2, c1 }) {}
		nor(system& sys, uint32_t ninputs) : nor(sys, "", ninputs) {}
		nor(system& sys, const std::string& name, uint32_t ninputs) : nor(name, sim::vector(sys, ninputs)) {}
		nor(const std::initializer_list<wire>& inputs) : nor("", inputs) {}
		nor(const std::string& name, const std::initializer_list<wire>& inputs) : nor(name, sim::vector(inputs)) {}
		nor(const vector& inputs) : nor("", inputs) {}
		nor(const std::string& name, const vector& inputs) 
			: component(getSystemAndThrowIfEmpty(inputs), name, 1, 0, 1, false, process())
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
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
			{
				auto newstate = sys->wirestates[comp->inputs[0]].get();
				for (auto i = 1u; i < comp->inputs.size(); i++)
				{
					newstate = newstate.ored(sys->wirestates[comp->inputs[i]].get());
				}
				newstate = newstate.inverted();
				auto state = sys->wirestates[comp->outputs[0]];
				if (state.get().transitionCleared() != newstate.transitionCleared())
				{
					auto nextstable = sys->now + comp->latency + rand() % sys->fluctuation;
					state.set(newstate, nextstable);
				}
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::nor& rhs)
{
	return s << rhs.q();
}

#endif
