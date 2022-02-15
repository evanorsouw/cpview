
#include <math.h>
#include <string>

#include "component.h"  
#include "componentstate.h"
#include "wirestate.h"
#include "system.h"
#include "wire.h"

sim::component::component(
	system sys, simtype type, const std::string name, uint32_t latency,
	uint32_t ninputs, uint32_t noutputs,
	std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process)
{
	_system = sys.state();
	_state = std::make_shared<componentstate>();

	_state->process = process;
	_state->type = type;
	_state->name = name;
	setlatency(latency);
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

void sim::component::setinput(uint32_t idx, const wire wire)
{
	if (idx >= getninputs())
		throw std::invalid_argument("component input index='" + std::to_string(idx) + "' is out of range");

	verifySameSystem(wire);
	_state->inputs[idx] = wire.id();
}

void sim::component::setinputs(uint32_t firstidx, const vector inputs)
{
	for (auto i = 0u; i < inputs.size(); ++i)
	{
		setinput(firstidx + i, inputs[i]);
	}
}

void sim::component::addinputs(const vector &inputs)
{
	for (auto it = inputs.begin(); it != inputs.end(); ++it)
	{
		auto& wire = *it;
		if (!_system.get())
		{
			_system = wire.systemstate();
		}
		else
		{
			verifySameSystem(wire);
		}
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

sim::vector sim::component::getoutputvector(uint32_t offset, uint32_t n) const
{
	if (offset + n > getnoutputs())
		throw std::invalid_argument("component outputvector range='" + std::to_string(offset + n) + "," + std::to_string(offset + n) + "' is out of range");

	sim::vector v(sim::system(_system), n);
	for (uint32_t i = 0; i < n; ++i)
	{
		v[i] = getoutput(offset + i);
	}

	return v;
}

sim::vector sim::component::getinputvector(uint32_t offset, uint32_t n) const
{
	if (offset + n > getninputs())
		throw std::invalid_argument("component inputvector range='" + std::to_string(offset + n) + "," + std::to_string(offset + n) + "' is out of range");

	sim::vector v(sim::system(_system), n);
	for (uint32_t i = 0; i < n; ++i)
	{
		v[i] = getinput(i + offset);
	}

	return v;
}

sim::wirestate sim::component::getwirestate(const wire &wire) const
{
	return system(_system).getwirestate(wire);
}

void sim::component::setwirestate(const wire& wire, wirestate state)
{
	system(_system).setwirestate(wire, state);
}

void sim::component::setwirestate(const wire& wire, wirestate state, uint32_t latency)
{
	system(_system).setwirestate(wire, state, latency);
}

