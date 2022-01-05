
#include <exception>
#include <math.h>
#include <memory>

#include "componentstate.h" 
#include "system.h" 

sim::system::system()
{
	_state = std::make_shared<systemstate>();

	auto id = createwire().id();
	_state->wirestates[id].set(wirestate::low(), 0);
	id = createwire().id();
	_state->wirestates[id].set(wirestate::high(), 0);
	_state->wirestates[id].set(wirestate::high(), 0);
	id = createwire().id();
	_state->wirestates[id].set(wirestate::undefined(), 0);
}

sim::wire sim::system::createwire(wirestate initialstate)
{
	auto id = (uint32_t)_state->wirestates.size();

	timedwirestate timedstate;
	timedstate.set(initialstate, 0);

	_state->wirestates.push_back(timedstate);
	_state->cachedwirestates.push_back(timedstate.get());
	return wire(_state, id);
}

sim::wirestate sim::system::getwirestate(wire wire) const
{
	return _state->cachedwirestates[wire.id()];
}

sim::wallclock sim::system::setwirestate(wire wire, wirestate newstate, uint32_t latency)
{
	if (wire.id() <= 2)
		throw std::invalid_argument("setwirestate cannot change state of fixed wire='" + std::to_string(wire.id()) + "'");

	auto state = _state->wirestates[wire.id()];
	auto nextstable = state.tget();
	if (state.get().logicstate() != newstate.logicstate())
	{
		 nextstable = (latency==0) 
			? _state->now 
			: _state->now + latency + (uint32_t)(rand() % _state->fluctuation);
	}
	state.set(newstate, nextstable);
	return nextstable;
}

void sim::system::registercomponent(::std::shared_ptr<componentstate> component)
{
	component->id = (uint32_t)_state->components.size();

	if (component->name.empty() || component->name[0] == '/')
	{
		char tmp[20];
		sprintf_s(tmp, sizeof(tmp), "unnamed%04d", component->id);
		component->name = tmp;
	}
	else
	{
		for (auto i=0u; i<_state->components.size(); ++i)
		{
			if (_state->components[i]->name == component->name)
				throw std::invalid_argument("a component with name='" + component->name + "' already exists");
		}
	}
	_state->components.push_back(component);
}

void sim::system::step(const wallclock& targettime)
{
	wallclock nextnow;
	for (;;)
	{
		nextnow = progress();
		if (nextnow >= targettime)
			break;
		_state->now = nextnow;
	}
	_state->now = targettime;
 }

sim::wallclock sim::system::progress()
{
	auto now = _state->now;	
	wallclock nextnow = syncCachedOutputs(wallclock::max());

	for (int i = 0; i < _state->components.size(); ++i)
	{
		auto& comp = _state->components[i];
		auto nextstable = comp->process(_state, comp, _state->cachedwirestates);
		if (nextstable > _state->now && nextstable < nextnow)
		{
			nextnow = nextstable;
		}
	}
	return nextnow;
}

sim::wallclock sim::system::syncCachedOutputs(wallclock nextnow)
{
	for (int i = 0; i < _state->wirestates.size(); ++i)
	{
		auto& state = _state->wirestates[i];
		auto& cachedstate = _state->cachedwirestates[i];
		auto wait = state.tget();
		if (_state->now >= wait)
		{
			cachedstate = state.get();
		}
		else if (wait < nextnow)
		{
			nextnow = wait;
			cachedstate.clearTransition();
		}
	}
	return nextnow;
}