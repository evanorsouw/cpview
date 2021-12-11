#include "input.h"
#include "system.h"

sim::input::input(std::shared_ptr<system> sys, std::string name, sim::wirestate initialvalue)
	: component(sys, simtype::input, name, 0, 0, 1)
{
	*this = initialvalue;
}

sim::input& sim::input::operator=(const sim::wirestate& rhs)
{
	setwirestate(getoutput(0), rhs);
	return *this;
}


