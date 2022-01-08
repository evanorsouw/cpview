
#ifndef _DRIVER_H_
#define _DRIVER_H_

#include <memory>
#include "component.h"
#include "outputtype.h"
#include "simtype.h"
#include "system.h"
#include "vector.h"

namespace sim {

	class driver : public component
	{
	public:
		struct driverdata {
			outputtype type;
		};

	public:
		driver(const driver& rhs) = default;
		driver(const wire input, outputtype type=outputtype::PushPull) : driver("", input, type) {}
		driver(const std::string name, const wire input, outputtype type = outputtype::PushPull) : driver(name, vector({ input }), type) {}
		driver(const vector input, outputtype type = outputtype::PushPull) : driver("", input, type) {}
		driver(const std::string name, const vector inputs, outputtype type = outputtype::PushPull)
			: component(getSystemAndThrowIfEmpty(inputs), simtype::driver, name, 0, 1, inputs.size(), process())
		{
			addinputs(inputs);
			auto data = new driverdata();
			data->type = type;
			setcompdata(data);
		}

		driver& setoe(const wire oe) { setinput(0, oe); return *this; }
		wire getoe() const { return getinput(0); }

		const sim::vector outputs() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return outputs(); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto oe = cachedoutputs[comp->inputs[0]];
				auto data = (driverdata*)(comp->data);
				auto nextstable = sys->now + 1;
				for (int i = 0; i < comp->outputs.size(); ++i)
				{
					auto nextstate = wirestate::undefined();
					if (oe.isHigh())
					{
						nextstate = cachedoutputs[comp->inputs[i + 1]];
						if (data->type == outputtype::PullDown && nextstate.isLow())
						{
							nextstate = wirestate::low(false);
						}
						else if (data->type == outputtype::PullUp && nextstate.isHigh())
						{
							nextstate = wirestate::high(false);
						}
					}
					else if (oe.isLow()) 
					{
						nextstate = wirestate::open();
					}
					sys->wirestates[comp->outputs[i]].set(nextstate, nextstable);
				}
				return nextstable;
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::driver& rhs)
{
	auto vec = rhs.outputs();
	for (auto i = 0u; i < vec.size(); ++i)
	{
		s << vec[i].state();
	}
	return s;
}

#endif

