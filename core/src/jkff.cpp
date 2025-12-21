
#include "jkff.h"
#include "wallclock.h"

using namespace sim;
jkff::jkff(const std::string& name, const wire& clk, const wire& j, const wire& k)
	: component(clk.getsystem(), name, 1, 0, 2, false, process())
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
			if (j.isLogicHigh())
			{
				if (k.isLogicHigh())
					nextstate = state.get().inverted();
				else if (k.isLogicLow())
					nextstate = wirestate::high();
			}
			else if (j.isLogicLow())
			{
				if (k.isLogicHigh())
					nextstate = wirestate::low();
				else if (k.isLogicLow())
					nextstate = state.get();
			}
			if (state.get().logicstate() != nextstate.logicstate())
			{
				auto nextstable = sys->now + comp->latency + rand() % sys->fluctuation;
				state.set(nextstate, nextstable);
				sys->wirestates[comp->outputs[1]].set(nextstate.inverted(), nextstable);
			}
		}
	};
};
