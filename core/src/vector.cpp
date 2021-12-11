
#include "system.h"
#include "vector.h"

sim::vector::vector(std::shared_ptr<sim::system> sys, uint32_t n)
{
	while (n-- > 0)
	{
		_bits.push_back(sys->undefined());
	}
}

sim::vector::vector(std::shared_ptr<sim::system> sys, std::initializer_list<wire> inputs)
	: vector(sys, inputs.size())
{
	auto it1 = _bits.begin();
	auto it2 = inputs.begin();
	while (it1 != _bits.end())
	{
		*it1++ = *it2++;
	}
}