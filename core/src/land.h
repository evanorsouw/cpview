
#ifndef _LAND_H_
#define _LAND_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	/* @brief logical AND operation on a vector or 2 or more wires.
	 */
	class land : public component
	{
	public:
		land(const land& rhs) = default;

		/* @brief construct an AND on 2 wires
		 * @param c1 wire1
		 * @param c2 wire2
		 */
		land(const wire& c1, const wire& c2) : land("", { c2, c1 }) {}

		/* @brief construct an AND on 2 wires with a name
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param c1 wire1
		 * @param c2 wire2
		 */
		land(const std::string& name, const wire& c1, const wire& c2) : land(name, { c2, c1 }) {}

		/* @brief construct an AND on 3 wires
		 * @param c1 wire1
		 * @param c2 wire2
		 * @param c3 wire3
		 */
		land(const wire& c1, const wire& c2, const wire& c3) : land("", { c3, c2, c1 }) {}

		/* @brief construct an AND on 3 wires with a name
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param c1 wire1
		 * @param c2 wire2
		 * @param c3 wire3
		 */
		land(const std::string& name, const wire& c1, const wire& c2, const wire& c3) : land(name, { c3, c2, c1 }) {}

		/* @brief construct an AND on 4 wires
		 * @param c1 wire1
		 * @param c2 wire2
		 * @param c3 wire3
		 * @param c4 wire4
		 */
		land(const wire& c1, const wire& c2, const wire& c3, const wire& c4) : land("", { c4, c3, c2, c1 }) {}

		/* @brief construct an AND on 4 wires with a name
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param c1 wire1
		 * @param c2 wire2
		 * @param c3 wire3
		 * @param c4 wire4
		 */
		land(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4) : land(name, { c4, c3, c2, c1 }) {}

		/* @brief construct an unconnected AND gate with N inputs.
		 * @param sys the clock system to work in
		 * @param ninputs the number of inputs for this and gate
		 */
		land(system& sys, uint32_t ninputs) : land(sys, "", ninputs) {}

		/* @brief construct an unconnected AND gate with N inputs with a name.
		 * @param sys the clock system to work in
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param ninputs the number of inputs for this and gate
		 */
		land(system& sys, const std::string& name, uint32_t ninputs) : land(name, sim::vector(sys, ninputs)) {}

		/* @brief construct an AND gate for a list of wires.
		 * @param inputs the wires to and
		 */
		land(const std::initializer_list<wire>& inputs) : land("", inputs) {}

		/* @brief construct an AND gate fo a list of wires with a name.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param ninputs the number of inputs for this and gate
		 */
		land(const std::string& name, const std::initializer_list<wire>& inputs) : land(name, sim::vector(inputs)) {}

		/* @brief construct an AND gate for a vector.
		 * @param inputs the vector to AND
		 */
		land(const vector& inputs) : land("", inputs) {}

		/* @brief construct an AND gate for a vector with a name.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param inputs the vector to AND
		 */
		land(const std::string& name, const vector& inputs) 
			: component(getSystemAndThrowIfEmpty(inputs), name, 1, 0, 1, false, process())
		{
			addinputs(inputs);
		}

		/* @brief Perform a logical AND of this instance its output with another wire. 
		 * @returns wire instance representing the AND-ed state
		 */
		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return q() & rhs; }

		/* @brief Perform a logical OR of this instance its output with another wire.
		 * @returns wire instance representing the OR-ed state
		 */
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return q() | rhs; }

		/* @brief Perform a logical XOR of this instance its output with another wire.
		 * @returns wire instance representing the XOR-ed state
		 */
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return q() ^ rhs; }

		/* @brief Perform a logical negate of this instance.
		 * @returns wire instance representing the inverted state of this instance.
		 */
		wire operator!() const { return !q(); }

		/* @brief get a connected input wire
		 * @param idx 0-based index of the input
		 * @return the connected wire
		 */
		wire getinput(uint32_t idx) const { return component::getinput(idx); }

		/* @return get the output wire. */
		wire q() const { return getoutput(0); }

		operator wire() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
			{
				auto newstate = sys->wirestates[comp->inputs[0]].get();
				for (auto i = 1u; i < comp->inputs.size(); i++)
				{
					newstate = newstate.anded(sys->wirestates[comp->inputs[i]].get());
				}
				auto state = sys->wirestates[comp->outputs[0]];
				if (state.get().transitionCleared() != newstate.transitionCleared())
				{
					auto nextstable = sys->now + comp->latency + rand() % sys->fluctuation;
					state.set(newstate, nextstable);
				}
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::land& rhs)
{
	return s << rhs.q();
}

#endif
