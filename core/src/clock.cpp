
#include "clock.h"
#include "wallclock.h"

using namespace sim;

clock::clock(system &sys, const std::string &name, uint32_t interval)
	: component(sys.state(), simtype::clock, name, std::max(2u, interval), 0, 1, process())
{
	sys.setwirestate(getoutput(0), wirestate::low());
}

std::function<void(systemstate *, const componentstate*)> clock::process()
{
	return [](systemstate* sys, const componentstate* comp)
	{
		auto ticksinside = sys->now.ticks() % comp->latency;
		auto phase = (ticksinside >= (comp->latency / 2));
		auto nextstate = phase ? wirestate::low() : wirestate::high();
		auto state = sys->wirestates[comp->outputs[0]];
		if (state.get().logicstate() != nextstate.logicstate())
		{
			auto nextstable = (sys->now - ticksinside) + (phase ? comp->latency : comp->latency / 2);
			state.set(nextstate, nextstable);
		}
	};
}
