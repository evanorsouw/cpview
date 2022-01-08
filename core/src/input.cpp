#include "input.h"
#include "land.h"
#include "system.h"

sim::input::input(system sys, const std::string name, const wirestate initialvalue)
	: component(sys, simtype::input, name, 0, 0, 1, process())
{
	*this = initialvalue;
}

sim::input& sim::input::operator=(const wirestate& rhs)
{
	setwirestate(q(), rhs);
	return *this;
}
