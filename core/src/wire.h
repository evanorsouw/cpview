
#ifndef _WIRE_H_
#define _WIRE_H_

#include <cstdint>

class wire
{
private:
	uint32_t _id;

public:
	wire(uint32_t id) : _id(id) {}
	wire(const wire& rhs) : _id(rhs._id) {}
	wire& operator=(const wire& rhs) = default;

	uint32_t id() const { return _id; }
};

#endif
