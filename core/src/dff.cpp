
#include "dff.h"
#include "wallclock.h"

using namespace sim;

dff::dff(const std::string &name, const wire &clk, const wire &d)
	: component(clk.getsystem(), simtype::dff, name, 1, 0, 2, process())
{
	verifySameSystem(clk, d);
	addinputs({ d,clk });
	setwirestate(getoutput(0), wirestate::low());
	setwirestate(getoutput(1), wirestate::high());
}

std::function<void(systemstate*, const componentstate*)> dff::process()
{
	return [](systemstate* sys, const componentstate* comp)
	{
		auto state = sys->wirestates[comp->outputs[0]];
		auto clk = sys->wirestates[comp->inputs[0]].get();
		if (clk.isRising())
		{
			auto d = sys->wirestates[comp->inputs[1]].get();
			if (state.get().logicstate() != d.logicstate())
			{
				auto nextstable = sys->now + comp->latency + (rand() % sys->fluctuation);
				state.set(d, nextstable);
				sys->wirestates[comp->outputs[1]].set(d.inverted(), nextstable);
			}
		}
	};
}
