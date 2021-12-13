#include "input.h"
#include "system.h"

sim::input::input(system sys, std::string name, wirestate initialvalue)
	: component(sys, simtype::input, name, 0, 0, 1)
{
	*this = initialvalue;
}

sim::input& sim::input::operator=(const wirestate& rhs)
{
	setwirestate(getoutput(0), rhs);
	return *this;
}


