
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
		reset(system sys, uint32_t delay) : reset(sys, "", delay) {}
		reset(system sys, std::string name, uint32_t delay);

		wire out() const { return getoutput(0); }

		operator wire() const { return out(); }

	private:
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp)
			{};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::reset& rhs)
{
	return s << rhs.out();
}

#endif

