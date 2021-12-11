
#include <math.h>
#include <string>

#include "component.h"  
#include "componentstate.h"
#include "wirestate.h"
#include "system.h"
#include "wire.h"

namespace sim
{

	component::component(std::shared_ptr<system> sys, simtype type, std::string name, uint32_t latency, uint32_t ninputs, uint32_t noutputs)
	{
		_system = sys;
		_state = std::make_shared<componentstate>();

		_state->process = [this](const std::vector<wirestate>& outputs) { return process(outputs); };
		_state->type = type;
		_state->name = name;
		_state->latency = latency;
		_system->registercomponent(_state);

		while (ninputs-- > 0)
		{
			_state->inputs.push_back(_system->undefined().id());
		}
		while (noutputs-- > 0)
		{
			_state->outputs.push_back(_system->createwire().id());
		}
	}

	void component::setinput(uint32_t idx, wire input)
	{
		if (idx >= getninputs())
			throw std::invalid_argument("component input index='" + std::to_string(idx) + "' is out of range");
		_state->inputs[idx] = input.id();
	}


	void component::addinputs(std::initializer_list<wire> inputs)
	{
		for (auto wire : inputs)
		{
			_state->inputs.push_back(wire.id());
		}
	}

	void component::addinputs(const vector& inputs)
	{
		for (auto wire : inputs)
		{
			_state->inputs.push_back(wire.id());
		}
	}

	wire component::getoutput(uint32_t idx) const
	{
		if (idx >= _state->outputs.size())
			throw std::invalid_argument("component output index='" + std::to_string(idx) + "' is out of range");
		return _system->getwire(_state->outputs[idx]);
	}

	wirestate component::getwirestate(wire wire) const
	{
		return _system->getwirestate(wire);
	}

	wallclock component::setwirestate(wire wire, wirestate state)
	{
		return _system->setwirestate(wire, state, getlatency());
	}
}
