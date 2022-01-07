
#include <math.h>
#include <string>

#include "part.h"  
#include "system.h"  

sim::part::part(system sys, std::string name)
{
	_system = sys.state();
	_state = std::make_shared<componentstate>();

	_state->process = [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs) {
		return sys->now + 1;
	};
	_state->type = sim::simtype::part;
	_state->name = name;
	_state->latency = 1;
	sys.registercomponent(_state);
}

sim::system sim::part::getsystem() const
{
	return system(_system);
}
