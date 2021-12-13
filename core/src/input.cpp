#include "input.h"
#include "land.h"
#include "system.h"

sim::input::input(system sys, std::string name, wirestate initialvalue)
	: component(sys, simtype::input, name, 0, 0, 1, process())
{
	*this = initialvalue;
}

sim::wire sim::input::operator&(const wire& rhs) const
{
	return sim::land(getsystem(), out(), rhs);
}

sim::input& sim::input::operator=(const wirestate& rhs)
{
	setwirestate(getoutput(0), rhs);
	return *this;
}



