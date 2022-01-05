
#ifndef _LNOT_H_
#define _LNOT_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "system.h"
#include "wallclock.h"

namespace sim
{
	class lnot : public component
	{
	public:
		lnot(const lnot& rhs) = default;
		lnot(wire w) : component(w.systemstate(), simtype::lor, "", 1, 0, 1, process()) { addinputs({ w }); }

		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return getoutput() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return getoutput() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return getoutput() ^ rhs; }
		wire operator!() const { return !getoutput(); }

		wire getinput() const { return component::getinput(0); }

		wire getoutput() const { return *this; }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto newstate = cachedoutputs[comp->inputs[0]].inverted();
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

inline std::ostream& operator <<(std::ostream& s, const sim::lnot& rhs)
{
	return s << rhs.getoutput();
}

#endif
