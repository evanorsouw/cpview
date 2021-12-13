
#ifndef _INPUT_H_
#define _INPUT_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class input : public component
	{
	public:
		input(const input& rhs) = default;

		input(system sys) : input(sys, std::string()) {}
		input(system sys, std::string name) : input(sys, name, wirestate::undefined()) {}
		input(system sys, wirestate initialvalue) : input(sys, "", initialvalue) {}
		input(system sys, std::string name, sim::wirestate initialvalue);

		wire operator&(const wire& rhs) const;

		input& operator=(const wirestate& rhs);
		wire out() const { return *this; }

		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return[](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				return wallclock::max();
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::input& rhs)
{
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
