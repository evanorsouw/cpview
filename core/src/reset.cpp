
#include "reset.h"
#include "system.h"

sim::reset::reset(sim::system sys, const std::string name, uint32_t delay) 
	: component(sys, simtype::reset, name, delay, 0, 1, process())
{
	auto out = getoutput(0);
	setwirestate(out, wirestate::high());
	setwirestate(out, wirestate::low(), delay);
}
