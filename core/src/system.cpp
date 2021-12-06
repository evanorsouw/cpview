
#include <exception>
#include <memory>

#include "componentstate.h" 
#include "system.h" 

namespace sim
{
	system::system()
	{
		_cachedwirestates[createwire().id()] = wirestate::low();
		_cachedwirestates[createwire().id()] = wirestate::high();
		_cachedwirestates[createwire().id()] = wirestate::undefined();
	}

	wire system::createwire() 
	{ 
		auto id = _allocatedWires++;
		_wirestates.push_back(timedwirestate());
		_cachedwirestates.push_back(wirestate::undefined());
		return id;
	}

	void system::setwirestate(wire wire, wirestate state, wallclock stabletime)
	{
		auto& output = _wirestates[wire.id()];
		output.set(state, stabletime);
	}

	wallclock system::getstabletime(uint32_t latency)
	{
		return _now + latency + (uint32_t)(rand() % _fluctuation);
	}

	void system::registercomponent(::std::shared_ptr<componentstate> component)
	{
		component->id = (uint32_t)_components.size();
		_components.push_back(component);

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
			auto wait = state.tset();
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