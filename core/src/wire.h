
#ifndef _WIRE_H_
#define _WIRE_H_

#include <cstdint>

#include "wirestate.h"

namespace sim
{
	class systemstate;
	class system;
	class vector;

	/* @brief Class representing a wire, or connection between an input and an output.
	 * An output can have multiple wires connected to it.
	 * An input has only 1 wire connected to it.,
	 */
	class wire
	{
	private:
		std::shared_ptr<systemstate> _systemstate;
		uint32_t _id;

	public:
		wire(const system& sys);
		wire(const system& sys, uint32_t id);
		wire(const wire& rhs) = default;
		wire& operator=(const wire& rhs) = default;

		/* @brief logical AND this wire with another wire. 
		 * @returns a new wire that represents the output wire of the AND gate
		 */
		wire operator &(const wire& rhs) const;

		/* @brief logical OR this wire with another wire.
		 * @returns a new wire that represents the output wire of the OR gate
		 */
		wire operator |(const wire& rhs) const;

		/* @brief logical-XOR this wire with another wire.
		 * @returns a new wire that represents the output wire of the XOR gate
		 */
		wire operator ^(const wire& rhs) const;

		/* @brief logical-negate this wire.
		 * @returns a new wire that represents the output wire of the invert gate
		 */
		wire operator !() const;

		/** @return the id assocaated with this wire */
		uint32_t id() const { return _id; }

		/** @return the state of the wire */
		wirestate state() const;

		/** set state of the wire */
		wire &state(wirestate s);

		/* returns a vector with an appended msb
		 * @param w the wire to add
		 * @return a new concatenated vector
		 */
		vector append(const wire& msb) const;

		/* returns a vector with an appended msb
		 * @param v the vector to add
		 * @returns a new concatenated vector
		 */
		vector append(const vector& msb) const;

		system getsystem() const;
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::wire& rhs)
{
	s << rhs.state();
	return s;
}


#endif
