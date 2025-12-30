
#ifndef _BUS_H_
#define _BUS_H_

#include "component.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim 
{
	/* @brief class that allows multiple wires to be connected directly without logic.
	 * A bus has N bits and the bus-state of each bit is typically determined by 2 or 
	 * more wires. For each individual bit, the wires should not have conflicting
	 * active states. This would lead to shorted-state. Similarly if none of the
	 * input wires for a bit are enabled, the bus state for this bit will be open.
	 * Wires connected to a bus typically need a driver in between to selectively
	 * enable only 1 of them.
	 */
	class bus : public component
	{
	public:
		bus(const bus& rhs) = default;

		/* @brief construct a bus instance for N bits.
		 * @param sys the clock system to use
		 * @param width the number of bits on this bus.
		 */
		bus(const system &sys, uint32_t width) : bus(sys, "", width) {}

		/* @brief construct a bus instance for N bits with a name.
		 * @param sys the clock system to use
		 * @param name the symbolic name of this instance for reporting purposes.
		 * @param width the number of bits on this bus.
		 */
		bus(const system &sys, const std::string &name, uint32_t width)
			: component(sys.state(), name, 0, 0, width, false, process()) { }

		/* @brief connect a vector to this bus. 
		 * @param source the vector to connect
		 * @returns this
		 */
		bus& connect(const vector &source)
		{
			if (source.size() != getnoutputs())
				throw std::invalid_argument("vector width='" + std::to_string(source.size()) + "' does not match bus width='" + std::to_string(getnoutputs()) + "'");

			addinputs(source);
			return *this;
		}

		/* @brief cast-way of getting to the output */
		vector q() const { return getoutputvector(0, getnoutputs()); }

		/* @brief cast-way of getting to the output */
		operator vector() const { return q(); }

		/* @param idx 0-based index of the wire of this bus to retrieve
		 * @returns the wire representing the combined state of the nth bit
		 */
		wire operator[](uint32_t idx) const
		{
			if (idx >= getnoutputs())
				throw std::invalid_argument("bus index out of range");
			return getoutput(idx);
		}

	private:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
				{
					if (comp->inputs.size() == 0)
						return;

					auto newstable = sys->now + comp->latency + rand() % sys->fluctuation;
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
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::bus& rhs)
{
	auto vec = rhs.q();
	for (const auto& i : vec)
	{
		s << i.state();
	}
	return s;
}

#endif

