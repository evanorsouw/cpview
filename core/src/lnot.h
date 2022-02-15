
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
		lnot(const wire w) : lnot("", w) {}
		lnot(std::string name, const wire w) : component(w.systemstate(), simtype::lor, name, 1, 0, 1, process()) { addinputs({ w }); }

		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return q() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return q() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return q() ^ rhs; }
		wire operator!() const { return !q(); }

		wire getinput() const { return component::getinput(0); }

		wire q() const { return getoutput(0); }

		operator wire() const { return q(); }

	private:
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp)
			{
				auto newstate = sys->wirestates[comp->inputs[0]].get().inverted();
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

inline std::ostream& operator <<(std::ostream& s, const sim::lnot& rhs)
{
	return s << rhs.q();
}

#endif
