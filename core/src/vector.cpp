
#include "system.h"
#include "vector.h"

sim::vector::vector(sim::system sys, uint32_t n)
{
	if (n > 63)
		throw std::invalid_argument("vector can be at most 63 bits");

	_system = sys.state();
	while (n-- > 0)
	{
		_bits.push_back(sys.undefined());
	}
}

sim::vector::vector(std::initializer_list<wire> inputs)
{
	if (inputs.size() == 0)
		throw std::invalid_argument("vector inputs cannot be empty");
	if (inputs.size() > 63)
		throw std::invalid_argument("vector can be at most 63 bits");

	auto first = true;
	for (auto it = inputs.begin(); it != inputs.end(); it++)
	{
		if (first)
		{
			_system = it->systemstate();
			first = false;
		}
		else
		{
			system::verifySame(_system, it->systemstate());
		}
		_bits.insert(_bits.begin(), *it);
	}
}

sim::vector &sim::vector::setvalue(uint64_t value)
{
	sim::system sys(_system);
	for (auto i = 0u; i < _bits.size(); ++i)
	{
		_bits[i] =  (value & 1) ? sys.high() : sys.low();
		value >>= 1;
	}
	return *this;
}

int64_t sim::vector::getvalue() const
{
	uint64_t value = 0;
	for (auto i = _bits.size(); i-- > 0;)
	{
		value <<= 1;
		auto bit = _bits[i].state().logicstate();
		if (bit == -1)
			return -1;
		value |= bit;
	}
	return value;
}
