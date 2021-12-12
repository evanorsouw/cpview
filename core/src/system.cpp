
#include <exception>
#include <math.h>
#include <memory>

#include "componentstate.h" 
#include "system.h" 

namespace sim
{
	system::system()
	{
		auto id = createwire().id();
		_wirestates[id].set(wirestate::low(), 0);
		id = createwire().id();
		_wirestates[id].set(wirestate::high(), 0);
		_wirestates[id].set(wirestate::high(), 0);
		id = createwire().id();
		_wirestates[id].set(wirestate::undefined(), 0);
	}

	wire system::createwire() 
	{ 
		auto id = _wirestates.size();
		
		timedwirestate timedstate;
		timedstate.set(wirestate::undefined(), 0);

		_wirestates.push_back(timedstate);	
		_cachedwirestates.push_back(timedstate.get());
		return id;
	}

	wirestate system::getwirestate(wire wire) const
	{
		//auto& state = _wirestates[wire.id()];
		//if (_now >= state.tget())
		//	return state.get();
		return _cachedwirestates[wire.id()];
	}

	wallclock system::setwirestate(wire wire, wirestate newstate, uint32_t latency)
	{
		if (wire.id() <= 2)
			throw std::invalid_argument("setwirestate cannot change state of fixed wire='" + std::to_string(wire.id()) + "'");

		auto state = _wirestates[wire.id()];
		if (state.get().transitionCleared() != newstate.transitionCleared())
		{
			auto nextstable = _now + latency + (uint32_t)(rand() % _fluctuation);
			state.set(newstate, nextstable);
		}
		return state.tget();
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
			if (now >= wait)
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
			if (nextstable > _now && nextstable < nextnow)
			{
				nextnow = nextstable;
			}
		}
		return nextnow;
	}
}