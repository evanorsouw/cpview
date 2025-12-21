#include "input.h"
#include "land.h"
#include "system.h"

sim::input::input(const system& sys, const std::string& name, wirestate initialvalue)
	: component(sys.state(), name, 0, 0, 1, false, process())
{
	*this = initialvalue;
}

sim::input& sim::input::operator=(wirestate rhs)
{
	setwirestate(q(), rhs);
	return *this;
}
