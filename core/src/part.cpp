
#include <string>

#include "part.h"  
#include "system.h"  

sim::part::part(const system &sys, const std::string &parttype, const std::string& name)
{
	_system = sys.state();
	_state = std::make_shared<componentstate>();

	_state->process = [](systemstate* sys, const componentstate* comp) {};
	_state->type = simtype::part;
	_state->name = name;
	_state->parttype = parttype;
	_state->latency = 1;
	sys.registercomponent(_state);
}

sim::system sim::part::getsystem() const
{
	return system(_system);
}
