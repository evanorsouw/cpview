
#ifndef _LNOT_H_
#define _LNOT_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "gate.h"
#include "system.h"
#include "wallclock.h"

namespace sim
{
	/* @brief logical NOT operation on a wire.
	 */
	class lnot : public gate
	{
	public:
		lnot(const lnot& rhs) = default;
		lnot(const wire &w) : lnot("", w) {}
		lnot(const std::string &name, const wire& w) 
			: gate(w.getsystem(), name, 1, 0, 1, false, process()) { addinputs({ w }); }

	private:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
			{
				auto newstate = sys->wirestates[comp->inputs[0]].get().inverted();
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

inline std::ostream& operator <<(std::ostream& s, const sim::lnot& rhs)
{
	return s << rhs.q();
}

#endif
