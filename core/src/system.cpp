
#include <memory>

#include "clock.h"
#include "componentstate.h" 
#include "system.h" 

sim::system::system()
{
	_state = std::make_shared<systemstate>();

	auto id = createwire().id();
	_state->wirestates[id].set(wirestate::low());
	id = createwire().id();
	_state->wirestates[id].set(wirestate::high());
	id = createwire().id();
	_state->wirestates[id].set(wirestate::undefined());
}

sim::wire sim::system::createwire(const wirestate initialstate) const
{
	auto id = (uint32_t)_state->wirestates.size();

	timedwirestate timedstate;
	timedstate.set(initialstate);

	_state->wirestates.push_back(timedstate);
	return wire(_state, id);
}

sim::wirestate sim::system::getwirestate(const wire &wire) const
{
	return _state->wirestates[wire.id()].get();
}

void sim::system::setwirestate(const wire& wire, wirestate newstate) const
{
	if (wire.id() <= 2)
		throw std::invalid_argument("setwirestate cannot change state of fixed wire='" + std::to_string(wire.id()) + "'");

	_state->wirestates[wire.id()].set(newstate);
}

void sim::system::setwirestate(const wire& wire, wirestate newstate, uint32_t latency) const
{
	if (wire.id() <= 2)
		throw std::invalid_argument("setwirestate cannot change state of fixed wire='" + std::to_string(wire.id()) + "'");

	_state->wirestates[wire.id()].set(newstate, _state->now+latency);
}

void sim::system::registercomponent(::std::shared_ptr<componentstate> component) const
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

void sim::system::stepUntil(const wallclock& targettime) const
{
	for (;;)
	{
		updateWireStatesForTime();
		processAllComponents();
		auto nextnow = findTimeWhenAnyWireBecomesStable();
		if (nextnow >= targettime)
			break;
		_state->now = nextnow;
	}
	_state->now = targettime;
}

sim::wallclock sim::system::stepTillStable() const
{
	for (;;)
	{
		updateWireStatesForTime();
		processAllComponents();
		auto nextnow = findTimeWhenAnyWireBecomesStable();
		if (nextnow == wallclock::max())
			break;
		_state->now = nextnow;
	}
	return _state->now;
}

void sim::system::stepRisingEdges(const wire& clk, int n) const
{
	verifySame(clk.getsystem().state());
	stepRisingEdges(getClockForWire(clk), n);
}

void sim::system::stepRisingEdges(const componentstate* clk, int n) const
{
	while (n-- > 0)
	{
		auto tickstogo = 0ll;
		auto ticksinclockcycle = _state->now.ticks() % clk->latency;
		if (ticksinclockcycle < clk->latency / 2)
		{
			tickstogo = clk->latency / 2 - ticksinclockcycle;
		}
		else
		{
			tickstogo = clk->latency - ticksinclockcycle + clk->latency / 2;
		}
		auto targettime = _state->now + tickstogo;
		stepUntil(targettime);
	}
}

void sim::system::stepTillClockedCondition(const wire& clk, std::function<bool()> condition) const
{
	verifySame(clk.getsystem().state());
	stepTillClockedCondition(getClockForWire(clk), condition);
}

void sim::system::stepTillClockedCondition(const componentstate *clk, std::function<bool()> condition) const
{
	do
	{
		stepRisingEdges(clk, 1);
	}
	while (!condition());
}

sim::componentstate *sim::system::getClockForWire(const wire &clk) const
{
	for (auto i=0u; i<_state->components.size(); ++i)
	{
		auto comp = _state->components[i];
		if (comp->is_clock && comp->outputs[0] == clk.id())
			return comp.get();
	}
	throw std::runtime_error((std::string("wire='") + std::to_string(clk.id()) + "' is not a clock").c_str());
}

void sim::system::processAllComponents() const
{
	auto pstate = _state.get();
	for (int i = 0; i < _state->components.size(); ++i)
	{
		const auto& comp = _state->components[i];
		comp->process(pstate, comp.get());
	}
}

void sim::system::updateWireStatesForTime() const
{
	for (int i = 0; i < _state->wirestates.size(); ++i)
	{
		_state->wirestates[i].updateForTime(_state->now);
	}
}

sim::wallclock sim::system::findTimeWhenAnyWireBecomesStable() const
{
	auto now = _state->now;
	auto nextstable = wallclock::max();
	for (int i = 0; i < _state->wirestates.size(); ++i)
	{
		auto next = _state->wirestates[i].whennext();
		if (next > now && next < nextstable)
		{
			nextstable = next;
		}
	}
	return nextstable;
}
