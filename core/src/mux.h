
#ifndef _MUX_H_
#define _MUX_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class mux : public component
	{
	public:
		struct muxdata {
			uint32_t nselector;
		};
	public:
		mux(const mux& rhs) = default;

		mux(sim::system sys, uint32_t n, uint32_t nselector) : mux(sys, "", n, nselector) {}
		mux(sim::system sys, const std::string name, uint32_t n, uint32_t nselector) : component(sys, simtype::mux, name, 1, nselector + (n << nselector), n, process()) 
		{ 
			auto data = new muxdata();
			data->nselector = nselector;
			setcompdata(data);
		}
		mux(const sim::wire selector, const sim::vector input0, const sim::vector input1) : mux("", selector, { input0, input1 }) {}
		mux(const std::string name, const sim::wire selector, const sim::vector input0, const sim::vector input1) : mux(name, selector, { input0, input1 }) {}
		mux(const sim::vector selector, const sim::vector input0, const sim::vector input1) : mux("", selector, { input0, input1 }) {}
		mux(const std::string name, const sim::vector selector, const sim::vector input0, const sim::vector input1) : mux(name, selector, { input0, input1 }) {}
		mux(const std::string name, const sim::wire selector, const sim::vector input0, const sim::vector input1, const sim::vector input2) : mux(name, selector, { input0, input1, input2 }) {}
		mux(const sim::vector selector, const sim::vector input0, const sim::vector input1, const sim::vector input2) : mux("", selector, { input0, input1, input2 }) {}
		mux(const std::string name, const sim::vector selector, const sim::vector input0, const sim::vector input1, const sim::vector input2) : mux(name, selector, { input0, input1, input2 }) {}
		mux(const std::string name, const sim::wire selector, const sim::vector input0, const sim::vector input1, const sim::vector input2, const sim::vector input3) : mux(name, selector, { input0, input1, input2,input3 }) {}
		mux(const sim::vector selector, const sim::vector input0, const sim::vector input1, const sim::vector input2, const sim::vector input3) : mux("", selector, { input0, input1, input2,input3 }) {}
		mux(const std::string name, const sim::vector selector, const sim::vector input0, const sim::vector input1, const sim::vector input2, const sim::vector input3) : mux(name, selector, { input0, input1, input2,input3 }) {}
		mux(const sim::wire selector, std::initializer_list<vector> inputs) : mux("", sim::vector(selector), inputs) {}
		mux(const std::string name, const sim::wire selector, std::initializer_list<vector> inputs) : mux(name, sim::vector(selector), inputs) {}
		mux(const sim::vector selector, std::initializer_list<vector> inputs) : mux("", selector, inputs) {}
		mux(const std::string name, const sim::vector selector, const std::initializer_list<vector> inputs)
			: component(getSystemAndThrowIfEmpty(selector), simtype::mux, name, 1, (uint32_t)(selector.size() + getMuxWidth(inputs) * (1<<  selector.size())), getMuxWidth(inputs), process())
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

		mux& setin(uint32_t idx, const vector inputs)
		{
			if (inputs.size() != getnoutputs())
				throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
			auto data = getcompdata<muxdata>();
			for (auto i=0u; i<getnoutputs(); ++i)
			{
				verifySameSystem(inputs[i]);
				setinput(data->nselector + idx * getnoutputs() + i, inputs[i]);
			}
			return *this;
		}
		vector getin(uint32_t idx) const { return getinputvector(idx * getnoutputs(), getnoutputs()); }
		mux& setsel(const vector selector)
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
		vector getsel() const { return getinputvector(0, getcompdata<muxdata>()->nselector); }

		vector q() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return q(); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				uint32_t sel = 0;
				auto data = (muxdata*)(comp->data);
				for (auto i = data->nselector; i-- > 0;)
				{
					auto state = cachedoutputs[comp->inputs[i]].logicstate();
					if (state == -1)
					{
						sel = -1;
						break;
					}
					sel = (sel << 1) | state;
				}
				auto idx = data->nselector + sel * comp->outputs.size();
				auto componentstable = wallclock::max();
				auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
				for (auto i = comp->outputs.size(); i-- > 0; )
				{
					auto nextstate = sel == -1 ? wirestate::undefined() : cachedoutputs[comp->inputs[idx + i]];
					auto state = sys->wirestates[comp->outputs[i]];
					if (state.get().logicstate() != nextstate.logicstate())
					{
						state.set(nextstate, nextstable);
						componentstable = nextstable;
					}
				}
				return componentstable;
			};
		}

		uint32_t getMuxWidth(std::initializer_list<vector> inputs)
		{
			if (inputs.size() == 0)
				throw std::invalid_argument("inputs may not be an empty list");
			return inputs.begin()->size();
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::mux& rhs)
{
	auto q = rhs.q();
	for (auto i = rhs.getnoutputs(); i-->0; )
	{
		s << q[i];
	}
	return s;
}

#endif
