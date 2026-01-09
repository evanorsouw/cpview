
#ifndef _DRIVER_H_
#define _DRIVER_H_

#include <memory>
#include "component.h"
#include "outputtype.h"
#include "system.h"
#include "vector.h"

namespace sim 
{
	/* @brief Class that controls the active state of a wire or vectors by an 
	 * external output-enable control. When the output is enabled, the drivers
	 * input signal is passed on. When the output is disabled, the drivers
	 * output is 'open'.
	 * The output of a driver can be PushPull, PullUp or PullDown.
	 */ 
	class driver : public component
	{
	public:
		struct driverdata : public componentdata {
			outputtype type = outputtype::PullUp;
		};

	public:
		driver(const driver& rhs) = default;

		/* @brief Construct a driver for a single wire
		 * @param input the input to buffer
		 * @param type the driver output type
		 */
		driver(const wire input, outputtype type = outputtype::PushPull) : driver("", input, type) {}

		/* @brief Construct a driver for a single wire with a name
		 * @param name the name of this instance for reporting purposes
		 * @param input the input to buffer
		 * @param type the driver output type
		 */
		driver(const std::string name, const wire input, outputtype type = outputtype::PushPull) : driver(name, vector({ input }), type) {}

		/* @brief Construct a driver for a vector
		 * @param input the input vector to buffer
		 * @param type the driver output type
		 */
		driver(const vector input, outputtype type = outputtype::PushPull) : driver("", input, type) {}

		/* @brief Construct a driver for a vector with a name
		 * @param name the name of this instance for reporting purposes
		 * @param input the input vector buffer
		 * @param type the driver output type
		 */
		driver(const std::string name, const vector inputs, outputtype type = outputtype::PushPull)
			: component(getSystemAndThrowIfEmpty(inputs), name, 0, 1, inputs.size(), false, process())
		{
			addinputs(inputs);
			auto data = new driverdata();
			data->type = type;
			setcompdata(data);
		}

		/* @brief control the output state of this driver.
		 * @param oe the wire that controls the output state of this driver
		 * @returns this
		 */
		driver& setoe(const wire oe) { setinput(0, oe); return *this; }

		/* @returns the OE wire that controls if the driver output is active or open. */
		wire getoe() const { return getinput(0); }

		/* @returns the output vector of this driver */
		const vector outputs() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return outputs(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
			{
				auto oe = sys->wirestates[comp->inputs[0]].get();
				auto data = (driverdata*)(comp->data);
				auto newstable = sys->now + comp->latency + rand() % sys->fluctuation;
				for (int i = 0; i < comp->outputs.size(); ++i)
				{
					auto nextstate = wirestate::undefined();
					if (oe.isLogicHigh())
					{
						nextstate = sys->wirestates[comp->inputs[i + 1]].get();
						if (data->type == outputtype::PullDown && nextstate.isLogicLow())
						{
							nextstate = wirestate::low(false);
						}
						else if (data->type == outputtype::PullUp && nextstate.isLogicHigh())
						{
							nextstate = wirestate::high(false);
						}
					}
					else if (oe.isLogicLow())
					{
						nextstate = wirestate::open();
					}
					auto& wire = sys->wirestates[comp->outputs[i]];
					wire.set(nextstate, newstable);
				}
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

