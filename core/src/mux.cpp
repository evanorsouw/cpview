
#include "mux.h"
#include "wallclock.h"

using namespace sim;

mux::mux(system& sys, const std::string& name, uint32_t n, uint32_t nselector)
	: component(sys.state(), simtype::mux, name, 1, nselector + (n << nselector), n, process())
{
	auto data = new muxdata();
	data->nselector = nselector;
	setcompdata(data);
}

mux::mux(const std::string& name, const vector& selector, const std::initializer_list<vector>& inputs)
	: component(getSystemAndThrowIfEmpty(selector), simtype::mux, name, 1, (selector.size() + getMuxWidth(inputs) * (1 << selector.size())), getMuxWidth(inputs), process())
{
	auto data = new muxdata();
	data->nselector = selector.size();
	setcompdata(data);
	setsel(selector);
	auto i = 0;
	for (auto it = inputs.begin(); it != inputs.end(); ++it)
	{
		setin(i++, *it);
	}
}

mux& mux::setin(uint32_t idx, const vector& inputs)
{
	if (inputs.size() != getnoutputs())
		throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
	auto data = getcompdata<muxdata>();
	for (auto i = 0u; i < getnoutputs(); ++i)
	{
		verifySameSystem(inputs[i]);
		setinput(data->nselector + idx * getnoutputs() + i, inputs[i]);
	}
	return *this;
}

mux& mux::setsel(const vector& selector)
{
	auto data = getcompdata<muxdata>();
	if (selector.size() != data->nselector)
		throw std::invalid_argument("selector size='" + std::to_string(selector.size()) + "' does not match excepted size='" + std::to_string(data->nselector) + "'");
	for (auto i = 0u; i < data->nselector; ++i)
	{
		setinput(i, selector[i]);
	}
	return *this;
}

std::function<void(systemstate*, const componentstate*)> mux::process()
{
	return [](systemstate* sys, const componentstate* comp)
	{
		uint32_t sel = 0;
		auto data = (muxdata*)(comp->data);
		for (auto i = data->nselector; i-- > 0;)
		{
			auto state = sys->wirestates[comp->inputs[i]].get().logicstate();
			if (state == -1)
			{
				sel = -1;
				break;
			}
			sel = (sel << 1) | state;
		}
		auto idx = data->nselector + sel * comp->outputs.size();
		auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
		for (auto i = comp->outputs.size(); i-- > 0; )
		{
			auto nextstate = sel == -1 ? wirestate::undefined() : sys->wirestates[comp->inputs[idx + i]].get();
			auto state = sys->wirestates[comp->outputs[i]];
			if (state.get().logicstate() != nextstate.logicstate())
			{
				state.set(nextstate, nextstable);
			}
		}
	};
}

uint32_t mux::getMuxWidth(const std::initializer_list<vector> &inputs)
{
	if (inputs.size() == 0)
		throw std::invalid_argument("inputs may not be an empty list");
	return inputs.begin()->size();
}
