
#include <exception>
#include <math.h>
#include <memory>

#include "componentstate.h" 
#include "system.h" 

namespace sim
{
	system::system()
	{
		_wirestates[createwire().id()].set(wirestate::low(), 0);
		_wirestates[createwire().id()].set(wirestate::high(), 0);
		_wirestates[createwire().id()].set(wirestate::high(), 0);
		_wirestates[createwire().id()].set(wirestate::undefined(), 0);
	}

	wire system::createwire() 
	{ 
		auto id = _allocatedWires++;
		_wirestates.push_back(timedwirestate());
		_cachedwirestates.push_back(wirestate::undefined());
		return id;
	}

	wirestate system::getwirestate(wire wire) const
	{
		auto& state = _wirestates[wire.id()];
		if (state.tget() <= _now)
			return state.get();
		return _cachedwirestates[wire.id()];
	}

	wallclock system::setwirestate(wire wire, wirestate state, uint32_t latency)
	{
		auto oldstate = _wirestates[wire.id()];
		if (oldstate.get() == state)
			return wallclock::max();

		auto nextstable = _now + latency + (uint32_t)(rand() % _fluctuation);
		_wirestates[wire.id()].set(state, nextstable);
		return nextstable;
	}

	void system::registercomponent(::std::shared_ptr<componentstate> component)
	{
		component->id = (uint32_t)_components.size();

		if (component->name.empty() || component->name[0] == '/')
		{
			char tmp[20];
			sprintf_s(tmp, sizeof(tmp), "unnamed%04d", component->id);
			component->name = tmp;
		}
		else
		{
			for (auto i=0u; i<_components.size(); ++i)
			{
				if (_components[i]->name == component->name)
					throw std::invalid_argument("a component with name='" + component->name + "' already exists");
			}
		}
		_components.push_back(component);
	}

	void system::step(const wallclock& targettime)
	{
		wallclock nextnow;
		for (;;)
		{
			nextnow = progress();
			if (nextnow >= targettime)
				break;
			_now = nextnow;
		}
		_now = targettime;
	}

	wallclock system::progress()
	{
		auto now = _now;
		wallclock nextnow = wallclock::max();
		for (int i = 0; i < _wirestates.size(); ++i)
		{
			auto& state = _wirestates[i];
			auto& cachedstate = _cachedwirestates[i];
			auto wait = state.tget();
			if (wait <= now)
			{
				cachedstate = state.get();
			}
			else if (wait < nextnow)
			{
				nextnow = wait;
				cachedstate.clearTransition();
			}
		}

		for (int i = 0; i < _components.size(); ++i)
		{
			auto& comp = _components[i];
			auto nextstable = comp->process(_cachedwirestates);
			if (nextstable < nextnow)
			{
				nextnow = nextstable;
			}
		}
		return nextnow;
	}
}