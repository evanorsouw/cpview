
#include "memory.h"

using namespace sim;

void memory::setword(uint32_t address, uint64_t word)
{
	auto data = getcompdata<memorydata>();
	auto maxaddress = 1 << data->addresslines;
	address = address % maxaddress;
	address *= data->bytesperword;

	for (int i = data->bytesperword; i-- > 0;)
	{
		data->bytes[address + i] = word & 0xFF;
		word >>= 8;
	}
}

uint64_t memory::getword(uint32_t address)
{
	auto data = getcompdata<memorydata>();
	auto maxaddress = 1 << data->addresslines;
	address = address % maxaddress;
	address *= data->bytesperword;

	uint64_t word = 0;
	for (auto i = 0u; i < data->bytesperword; i++)
	{
		word = (word << 8) | data->bytes[address + i];
	}
	auto mask = (1 << data->wordsize) - 1;
	return word & mask;
}

memory& memory::setaddress(vector address)
{
	if (address.size() != addresslines())
		throw std::invalid_argument("address vector size='" + std::to_string(address.size()) + "' does not match addresslines='" + std::to_string(addresslines()) + "'");

	for (auto i = 0u; i < address.size(); ++i)
	{
		setinput(3 + i, address[i]);
	}
	return *this;
}

memory& memory::setaddress(uint32_t address)
{
	auto data = getcompdata<memorydata>();
	auto sys = getsystem();
	for (auto i = 0u; i < data->addresslines; ++i)
	{
		setinput(3 + data->addresslines - i - 1, (address & (1u << i)) ? sys.high() : sys.low());
	}
	return *this;
}

memory& memory::setdata(vector word)
{
	auto data = getcompdata<memorydata>();
	if (word.size() != data->wordsize)
		throw std::invalid_argument("vector size='" + std::to_string(word.size()) + "' does not match wordsize='" + std::to_string(data->wordsize) + "'");

	auto sys = getsystem();
	for (auto i = 0u; i < data->wordsize; ++i)
	{
		setinput(3 + data->addresslines + i, word[i]);
	}
	return *this;
}
