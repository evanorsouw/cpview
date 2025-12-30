
#ifndef _GATE_H_
#define _GATE_H_

#include "component.h"

namespace sim
{
	class system;

	class gate : public component
	{
	protected:
		gate(const sim::system& sys, const std::string& name, uint32_t latency,
			uint32_t ninputs, uint32_t noutputs, bool is_clock,
			std::function<void(systemstate*, const componentstate*)> process)
			: component(sys, name, latency, ninputs, noutputs, is_clock, process) {}

	public:
		wire operator&(const wire& rhs) const { verifySameSystem(rhs); return q() & rhs; }
		wire operator|(const wire& rhs) const { verifySameSystem(rhs); return q() | rhs; }
		wire operator^(const wire& rhs) const { verifySameSystem(rhs); return q() ^ rhs; }
		wire operator!() const { return !q(); }

		/* @returns the output of this element */
		wire q() const { return getoutput(0); }

		/* @brief append another wire to form a 2 bit vector 
		 * @param rhs the wire to append as MSB
		 * @return the newly created vector
		 */
		vector append(const wire rhs) const { return vector(*this, rhs); }

		/* @brief append a vector to form a new vector 1 bit longer
		 * @param rhs the vector to append as MSB
		 * @return the newly created vector
		 */
		vector append(const vector rhs) const { return rhs.prepend(*this); }

		operator wire() const { return q(); }
	};
}

#endif
