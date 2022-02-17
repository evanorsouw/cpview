#include "input.h"
#include "land.h"
#include "system.h"

sim::input::input(system& sys, const std::string& name, wirestate initialvalue)
	: component(sys.state(), simtype::input, name, 0, 0, 1, process())
{
	*this = initialvalue;
}

sim::input& sim::input::operator=(wirestate rhs)
{
	setwirestate(q(), rhs);
	return *this;
}
