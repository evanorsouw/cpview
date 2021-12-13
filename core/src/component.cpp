
#include <math.h>
#include <string>

#include "component.h"  
#include "componentstate.h"
#include "wirestate.h"
#include "system.h"
#include "wire.h"

sim::component::component(
	system sys, simtype type, std::string name, uint32_t latency, 
	uint32_t ninputs, uint32_t noutputs,
	std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process)
{
	_system = sys.state();
	_state = std::make_shared<componentstate>();

	_state->process = process;
	_state->type = type;
	_state->name = name;
	_state->latency = latency;
	sys.registercomponent(_state);

	while (ninputs-- > 0)
	{
		_state->inputs.push_back(sys.undefined().id());
	}
	while (noutputs-- > 0)
	{
		_state->outputs.push_back(sys.createwire().id());
	}
}

void sim::component::setinput(uint32_t idx, wire input)
{
	if (idx >= getninputs())
		throw std::invalid_argument("component input index='" + std::to_string(idx) + "' is out of range");
	_state->inputs[idx] = input.id();
}


void sim::component::addinputs(std::initializer_list<wire> inputs)
{
	for (auto wire : inputs)
	{
		_state->inputs.push_back(wire.id());
	}
}

void sim::component::addinputs(const vector& inputs)
{
	for (auto wire : inputs)
	{
		_state->inputs.push_back(wire.id());
	}
}

sim::system sim::component::getsystem() const
{
	return system(_system);
}


sim::wire sim::component::getoutput(uint32_t idx) const
{
	if (idx >= _state->outputs.size())
		throw std::invalid_argument("component output index='" + std::to_string(idx) + "' is out of range");
	return system(_system).getwire(_state->outputs[idx]);
}

sim::wirestate sim::component::getwirestate(wire wire) const
{
	return system(_system).getwirestate(wire);
}

sim::wallclock sim::component::setwirestate(wire wire, wirestate state)
{
	return system(_system).setwirestate(wire, state, getlatency());
}

