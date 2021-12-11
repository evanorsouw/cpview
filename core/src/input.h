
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

		input(std::shared_ptr<system> sys) : input(sys, std::string()) {}
		input(std::shared_ptr<system> sys, std::string name) : input(sys, name, wirestate::undefined()) {}
		input(std::shared_ptr<system> sys, sim::wirestate initialvalue) : input(sys, "", initialvalue) {}
		input(std::shared_ptr<system> sys, std::string name, sim::wirestate initialvalue);

		input& operator=(const wirestate& rhs);
		wire out() const { return *this; }

		wallclock process(const std::vector<wirestate>& cachedoutputs)
		{
			return wallclock::max();
		}
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::input& rhs)
{
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
