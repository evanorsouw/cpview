
#include "gatedlatch.h"
#include "wallclock.h"

using namespace sim;

gatedlatch::gatedlatch(const std::string &name, const vector& inputs, const wire& enable, const wire& reset)
	: component(enable.getsystem(), name, 1, inputs.size() + 2, inputs.size(), false, process()) 
{ 
	setreset(reset);
	setenable(enable);
	setin(inputs); 
}

gatedlatch & gatedlatch::setin(const vector& inputs)
{
	if (inputs.size() != getnoutputs())
		throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
	for (auto i = 0u; i < inputs.size(); i++)
	{
		verifySameSystem(inputs[i]);
		setinput(i + 2, inputs[i]);
	}
	return *this;
}

gatedlatch& gatedlatch::setenable(const wire& enable)
{
	setinput(0, enable);
	return *this;
}

gatedlatch& gatedlatch::setreset(const wire &reset)
{
	setinput(1, reset);
	return *this;
}

std::function<void(systemstate*, const componentstate*)> gatedlatch::process()
{
	return [](systemstate* sys, const componentstate* comp)
	{
		auto newstable = sys->now + comp->latency + rand() % sys->fluctuation;
		auto enable = sys->wirestates[comp->inputs[0]].get();
		auto reset =  sys->wirestates[comp->inputs[1]].get();
		if (enable.isLogicUndefined() || reset.isLogicUndefined())
		{
			auto nextstate = wirestate::undefined();
			for (auto i = 0u; i < comp->outputs.size(); i++)
			{
				auto state = sys->wirestates[comp->outputs[i]];
				if (state.get().logicstate() != nextstate.logicstate())
				{
					state.set(nextstate, newstable);
				}
			}
		}
		else if (reset.isLogicHigh())
		{
			auto nextstate = wirestate::low();
			for (auto i = 0u; i < comp->outputs.size(); i++)
			{
				auto state = sys->wirestates[comp->outputs[i]];
				if (state.get().logicstate() != nextstate.logicstate())
				{
					state.set(nextstate, newstable);
				}
			}
		}
		else if (enable.isLogicHigh())
		{
			for (auto i = 0u; i < comp->outputs.size(); i++)
			{
				auto state = sys->wirestates[comp->outputs[i]];
				auto nextstate = sys->wirestates[comp->inputs[2 + i]].get();
				if (state.get().logicstate() != nextstate.logicstate())
				{
					state.set(nextstate, newstable);
				}
			}
		}
	};
}
