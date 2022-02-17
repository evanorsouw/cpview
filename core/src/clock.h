
#ifndef _CLOCK_H_
#define _CLOCK_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	class clock : public component
	{
	public:
		clock(const clock& rhs) = default;

		clock(system &sys, uint32_t interval) : clock(sys, "", interval) {}
		clock(system &sys, const std::string &name, uint32_t interval);

		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return out() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return out() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return out() ^ rhs; }
		wire operator!() const { return !out(); }

		operator wire() const { return out(); }

		wire out() const { return getoutput(0); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::clock& rhs)
{
	s << rhs.out().state();
	return s;
}

#endif
