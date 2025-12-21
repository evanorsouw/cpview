
#include "reset.h"
#include "system.h"

sim::reset::reset(system &sys, const std::string &name, uint32_t delay) 
	: component(sys.state(), name, delay, 0, 1, false, process())
{
	auto out = getoutput(0);
	setwirestate(out, wirestate::low());
	setwirestate(out, wirestate::high(), delay);
}
