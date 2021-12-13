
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
		lnot(system sys, wire w) : component(sys, simtype::lor, "", 1, 0, 1) { addinputs({ w }); }

		wire out() const { return *this; }

		wallclock process(const std::vector<wirestate>& cachedoutputs)
		{
			auto state = cachedoutputs[getinput(0).id()];
			return setwirestate(out(), state.inverted());
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::lnot& rhs)
{
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
