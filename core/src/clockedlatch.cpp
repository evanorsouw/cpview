
#include "clockedlatch.h"

using namespace sim;

clockedlatch::clockedlatch(const std::string& name, const vector& inputs, const wire& clk)
	: component(clk.getsystem(), simtype::latch, name, 1, inputs.size() + 1, inputs.size(), process()) 
{ 
	verifySameSystem(clk.getsystem(), inputs.getsystem());
	setclock(clk); 
	setin(inputs);
}

std::function<void(systemstate*, const componentstate*)> clockedlatch::process()
{
	return [](systemstate* sys, const componentstate* comp)
	{
		if (sys->wirestates[comp->inputs[0]].get().isRising())
		{
			auto nextstable = sys->now + comp->latency + rand() % sys->fluctuation;
			for (auto i = 0u; i < comp->outputs.size(); i++)
			{
				auto state = sys->wirestates[comp->outputs[i]];
				auto nextstate = sys->wirestates[comp->inputs[1 + i]].get();
				if (state.get().logicstate() != nextstate.logicstate())
				{
					state.set(nextstate, nextstable);
				}
			}
		}
	};
}
