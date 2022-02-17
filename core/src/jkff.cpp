
#include "jkff.h"
#include "wallclock.h"

using namespace sim;
jkff::jkff(const std::string& name, const wire& clk, const wire& j, const wire& k)
	: component(clk.getsystem(), simtype::jkff, name, 1, 0, 2, process())
{
	addinputs({ k,j,clk });
	getsystem().setwirestate(getoutput(0), wirestate::low());
	getsystem().setwirestate(getoutput(1), wirestate::high());
}

std::function<void(systemstate*, const componentstate*)> jkff::process()
{
	return [](systemstate *sys, const componentstate *comp)
	{
		auto state = sys->wirestates[comp->outputs[0]];
		auto clk = sys->wirestates[comp->inputs[0]].get();
		if (clk.isRising())
		{
			auto j = sys->wirestates[comp->inputs[1]].get();
			auto k = sys->wirestates[comp->inputs[2]].get();
			wirestate nextstate = wirestate::undefined();
			if (j.isHigh())
			{
				if (k.isHigh())
					nextstate = state.get().inverted();
				else if (k.isLow())
					nextstate = wirestate::high();
			}
			else if (j.isLow())
			{
				if (k.isHigh())
					nextstate = wirestate::low();
				else if (k.isLow())
					nextstate = state.get();
			}
			if (state.get().logicstate() != nextstate.logicstate())
			{
				auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
				state.set(nextstate, nextstable);
				sys->wirestates[comp->outputs[1]].set(nextstate.inverted(), nextstable);
			}
		}
	};
};
