
#ifndef _RESET_H_
#define _RESET_H_

#include "clock.h"
#include "component.h"

namespace sim 
{
	class reset : public component
	{
	public:
		reset(const reset& rhs) = default;
		reset(system& sys, uint32_t delay) : reset(sys, "", delay) {}
		reset(system& sys, const std::string& name, uint32_t delay);

		wire out() const { return getoutput(0); }

		operator wire() const { return out(); }
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::reset& rhs)
{
	return s << rhs.out();
}

#endif

