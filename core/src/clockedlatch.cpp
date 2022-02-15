
#include "clockedlatch.h"

sim::clockedlatch::clockedlatch(const std::string name, const vector inputs, const wire clk)
	: component(clk.systemstate(), simtype::latch, name, 1, inputs.size() + 1, inputs.size(), process()) 
{ 
	verifySameSystem(clk.systemstate(), inputs.getsystem());
	setclock(clk); 
	setin(inputs);
}

std::function<void(std::shared_ptr<sim::systemstate>, std::shared_ptr<sim::componentstate>)> sim::clockedlatch::process()
{
	return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp)
	{
		if (sys->wirestates[comp->inputs[0]].get().isRising())
		{
			auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
			for (auto i = 0u; i < comp->outputs.size(); i++)
			{
				auto state = sys->wirestates[comp->outputs[i]];
				auto nextstate = sys->wirestates[comp->inputs[i + 1]].get();
				if (state.get().logicstate() != nextstate.logicstate())
				{
					state.set(nextstate, nextstable);
				}
			}
		}
	};
}
