
#include "bus.h"

using namespace sim;

bus::bus(system &sys, const std::string &name, uint32_t width)
	: component(sys.state(), simtype::bus, name, 0, 0, width, process())
{
}

bus& bus::connect(const vector &source)
{
	if (source.size() != getnoutputs())
		throw std::invalid_argument("vector width='" + std::to_string(source.size()) + "' does not match bus width='" + std::to_string(getnoutputs()) + "'");

	addinputs(source);
	return *this;
}

wire bus::operator[](uint32_t idx) const
{
	if (idx >= getnoutputs())
		throw std::invalid_argument("bus index out of range");
	return getoutput(idx);
}

std::function<void(systemstate*, const componentstate*)> bus::process()
{
	return [](systemstate* sys, const componentstate* comp)
	{
		if (comp->inputs.size() == 0)
			return;

		auto newstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
		for (auto i = 0u; i < comp->outputs.size(); ++i)
		{
			auto nextstate = sys->wirestates[comp->inputs[i]].get();
			for (auto j = i + comp->outputs.size(); j < comp->inputs.size(); j += comp->outputs.size())
			{
				nextstate = nextstate.combine(sys->wirestates[comp->inputs[j]].get());
			}
			auto& wire = sys->wirestates[comp->outputs[i]];
			wire.set(nextstate, newstable);
		}
	};
}
