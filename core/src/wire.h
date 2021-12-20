
#ifndef _WIRE_H_
#define _WIRE_H_

#include <cstdint>
#include "timedwirestate.h"

namespace sim
{
	class systemstate;

	class wire
	{
	private:
		std::shared_ptr<systemstate> _system;
		uint32_t _id;

	public:
		wire(std::shared_ptr<systemstate> sys, uint32_t id) : _system(sys), _id(id) {}
		wire(const wire& rhs) = default;
		wire& operator=(const wire& rhs) = default;

		wire operator &(const wire& rhs) const;
		wire operator |(const wire& rhs) const;
		wire operator ^(const wire& rhs) const;
		wire operator !() const;

		/** @return the id assocaated with this wire */
		uint32_t id() const { return _id; }

		/** @return the state of the wire */
		wirestate state() const;

		std::shared_ptr<systemstate> systemstate() const { return _system; }
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::wire& rhs)
{
	s << rhs.state();
	return s;
}


#endif
