
#include "system.h"
#include "vector.h"

sim::vector::vector(const system &sys, uint32_t n)
{
	if (n > 63)
		throw std::invalid_argument("vector can be at most 63 bits");

	_system = sys.state();
	while (n-- > 0)
	{
		_bits.push_back(sys.undefined());
	}
}

sim::vector::vector(const std::initializer_list<wire> &inputs)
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
			_system = it->getsystem().state();
			first = false;
		}
		else
		{
			system::verifySame(_system, it->getsystem());
		}
		_bits.insert(_bits.begin(), *it);
	}
}

sim::vector sim::vector::operator &(const vector& rhs) const
{
	vector out(getsystem(), size());

	if (size() != rhs.size())
		throw std::invalid_argument("vector size for and-ing must be equal");

	for (auto i = 0u; i < size(); ++i)
	{
		out[i] = _bits[i] & rhs._bits[i];
	}
	return out;
}

sim::vector sim::vector::operator |(const vector& rhs) const
{
	vector out(getsystem(), size());

	if (size() != rhs.size())
		throw std::invalid_argument("vector size for or-ing must be equal");

	for (auto i = 0u; i < size(); ++i)
	{
		out[i] = _bits[i] | rhs._bits[i];
	}
	return out;
}

sim::vector sim::vector::operator ^(const vector& rhs) const
{
	vector out(getsystem(), size());

	if (size() != rhs.size())
		throw std::invalid_argument("vector size for xor-ing must be equal");

	for (auto i = 0u; i < size(); ++i)
	{
		out[i] = _bits[i] ^ rhs._bits[i];
	}
	return out;
}

sim::vector sim::vector::operator !() const
{
	vector out(getsystem(), size());

	for (auto i = 0u; i < size(); ++i)
	{
		out[i] = !_bits[i];
	}
	return out;
}

sim::vector sim::vector::sub(uint32_t start, uint32_t len) const
{
	if (start+len > size())
		throw std::invalid_argument("vector sub arguments exceed vector size");

	vector vsub(getsystem(), len);
	for (auto i = 0u; i < len; ++i)
	{
		vsub._bits[i] = _bits[start + i];
	}
	return vsub;
}

sim::vector sim::vector::append(const wire &w) const
{
	vector vnew(getsystem(), size());

	for (auto i = 0u; i < size(); ++i)
	{
		vnew._bits[i] = _bits[i];
	}
	vnew._bits.push_back(w);

	return vnew;
}

sim::vector sim::vector::append(const vector &v) const
{
	vector vnew(getsystem(), size() + v.size());

	for (auto i = 0u; i < size(); ++i)
	{
		vnew._bits[i] = _bits[i];
	}
	for (auto i = 0u; i < v.size(); ++i)
	{
		vnew._bits[size() + i] = v._bits[i];
	}

	return vnew;
}

sim::vector sim::vector::append(uint32_t n) const
{
	vector vnew(getsystem(), size() + n);

	for (auto i = 0u; i < size(); ++i)
	{
		vnew._bits[i] = _bits[i];
	}
	for (auto i = 0u; i < n; ++i)
	{
		vnew._bits[size() + i] = getsystem().low();
	}

	return vnew;
}

sim::vector sim::vector::prepend(const wire &w) const
{
	vector vnew(getsystem(), size() + 1);

	vnew._bits[0] = w;
	for (auto i = 0u; i < size(); ++i)
	{
		vnew._bits[i + 1] = _bits[i];
	}

	return vnew;
}

sim::vector sim::vector::prepend(const vector &v) const
{
	vector vnew(getsystem(), size() + v.size());

	for (auto i = 0u; i < v.size(); ++i)
	{
		vnew._bits[i] = v._bits[i];
	}
	for (auto i = 0u; i < size(); ++i)
	{
		vnew._bits[v.size() + i] = _bits[i];
	}

	return vnew;
}

sim::vector sim::vector::extendlow(uint32_t n) const
{
	if (n < size())
		throw std::invalid_argument("cannot extend a vector to a smaller size");

	vector vnew(getsystem(), n);

	for (auto i = 0u; i < n; ++i)
	{
		if (i < size())
		{
			vnew._bits[i] = _bits[i];
		}
		else
		{
			vnew._bits[i] = getsystem().low();
		}
	}
	return vnew;
}

sim::vector sim::vector::signextend(uint32_t n) const
{
	if (n < size())
		throw std::invalid_argument("cannot extend a vector to a smaller size");

	vector vnew(getsystem(), n);

	for (auto i = 0u; i < n; ++i)
	{
		if (i < size())
		{
			vnew._bits[i] = _bits[i];
		}
		else
		{
			vnew._bits[i] = _bits[size()-1];
		}
	}
	return vnew;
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
