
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
		bus(const system &sys, const std::string &name, uint32_t width);

		/* @brief connect a vector to this bus. 
		 * @param source the vector to connect
		 * @returns this
		 */
		bus& connect(const vector &source);

		/* @returns the resulting output vector with the combined wires of this bus.*/
		const vector outputs() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return outputs(); }

		/* @param idx 0-based index of the wire of this bus to retrieve
		 * @returns the wire representing the combined state of the nth bit
		 */
		wire operator[](uint32_t idx) const;

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::bus& rhs)
{
	auto vec = rhs.outputs();
	for (const auto& i : vec)
	{
		s << i.state();
	}
	return s;
}

#endif

