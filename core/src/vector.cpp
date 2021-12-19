
#include "system.h"
#include "vector.h"

sim::vector::vector(sim::system sys, uint32_t n)
{
	_system = sys.state();
	while (n-- > 0)
	{
		_bits.push_back(sys.undefined());
	}
}

sim::vector::vector(sim::system sys, std::initializer_list<wire> inputs)
	: vector(sys, inputs.size())
{
	auto it1 = _bits.begin();
	auto it2 = inputs.begin();
	while (it1 != _bits.end())
	{
		*it1++ = *it2++;
	}
}

sim::vector &sim::vector::setvalue(uint64_t value)
{
	sim::system sys(_system);
	for (auto i = 0u; i < _bits.size(); ++i)
	{
		_bits[i] =  (value & (1<<i)) ? sys.high() : sys.low();
	}
	return *this;
}

uint64_t sim::vector::getvalue() const
{
	uint64_t value = 0;
	for (auto i = 0u; i < _bits.size(); ++i)
	{
		if (_bits[i].state().isHigh())
		{
			value |= 1 << i;
		}
	}
	return value;
}
