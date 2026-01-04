
#include <cstring>

#include "memory.h"

using namespace sim;

memory::memory(std::string name, uint32_t addresslines, uint32_t wordsize, const wire oe, const wire we, const wire cs)
	: component(oe.getsystem(), name, 1, addresslines + wordsize + 3, wordsize, false, process())
{
	if (wordsize < 1 || wordsize > 128)
		throw std::invalid_argument("memory wordsize='" + std::to_string(wordsize) + "' is out of range [1,128]");
	if (addresslines < 1 || addresslines > 64)
		throw std::invalid_argument("memory wordsize='" + std::to_string(wordsize) + "' is out of range [1,64]");
	auto data = new memorydata();
	data->addresslines = addresslines;
	data->wordsize = wordsize;
	data->bytesperword = (wordsize + 7) / 8;
	auto space = data->bytesperword * (1ll << addresslines);
	if (space > 16 * 1024 * 1024)
		throw std::runtime_error("memory exceed 16Mb");
	data->bytes = new uint8_t[space];
	memset(data->bytes, 0, space);
	setcompdata(data);
	setinput(0, cs);
	setinput(1, oe);
	setinput(2, we);
}

void memory::setword(uint32_t address, std::initializer_list<uint128_t> words)
{
	for(auto w : words)
	{
		_setword(getcompdata<memorydata>(), address++, w);
	}
}

std::function<void(systemstate *, const componentstate*)> memory::process()
{
	return [](systemstate *sys, const componentstate *comp)
	{
		auto readstable = sys->now + comp->latency + rand() % sys->fluctuation;
		auto data = (memorydata*)comp->data;
		auto cs = sys->wirestates[comp->inputs[0]].get();
		auto oe = sys->wirestates[comp->inputs[1]].get();
		auto we = sys->wirestates[comp->inputs[2]].get();
		auto setOpenState = true;
		if (cs.isLogicLow() && oe.isLogicLow() && we.isLogicHigh())
		{	// read
			auto address = _getaddress(data, sys, comp);
			if (!address.has_value())
			{
                for (auto i = 0u; i < data->wordsize; i++)
                {
                    sys->wirestates[comp->outputs[i]].set(wirestate::undefined(), readstable);
                }
			}
			else
			{
				auto word = _getword(data, address.value());
				for (auto i = 0u; i < data->wordsize; i++)
				{
					auto mask = uint128_t(1) << i;
					auto bit = word & mask;
					auto& state = sys->wirestates[comp->outputs[i]];
					state.set(bit ? wirestate::high() : wirestate::low(), readstable);
				}
			}
            setOpenState = false;
		}
		else if (cs.isLogicLow() && we.isLogicLow())
		{	// write
			auto address = _getaddress(data, sys, comp);
			uint128_t word;
			for (auto i = 0u; i < data->wordsize; i++)
			{
				if (sys->wirestates[comp->inputs[(uint32_t)(3 + data->addresslines + i)]].get().isLogicHigh())
				{
					word |= uint128_t(1) << i;
				}
			}
			_setword(data, address.value(), word);
		}
		if (setOpenState)
		{
			for (auto i = 0u; i < comp->outputs.size(); i++)
			{
				auto state = sys->wirestates[comp->outputs[i]];
				state.set(wirestate::open(), readstable);
			}
		}
	};
}

std::optional<uint64_t> memory::_getaddress(memorydata* data, systemstate* sys, const componentstate* comp)
{
	uint64_t address = 0;
	for (auto i = 0u; i < data->addresslines; i++)
	{
		auto state = sys->wirestates[comp->inputs[(uint32_t)(3 + i)]].get();
		if (state.isLogicUndefined())
			return std::optional<uint64_t>();
		if (state.isLogicHigh())
		{
			address |= 1ull << i;
		}
	}
	return address;
}

uint128_t memory::_getword(memorydata* data, uint64_t address)
{
	auto maxaddress = 1 << data->addresslines;
	address = address % maxaddress;
	address *= data->bytesperword;

	uint128_t word = 0;
	for (auto i = 0u; i < data->bytesperword; i++)
	{
		word = word << 8;
		word = word | data->bytes[address + i];
	}
	auto mask = ~(uint128_t(-1) << data->wordsize);
	return word & mask;
}

void memory::_setword(memorydata* data, uint64_t address, uint128_t word)
{
	auto maxaddress = 1 << data->addresslines;
	address = address % maxaddress;
	address *= data->bytesperword;

	for (int i = data->bytesperword; i-- > 0;)
	{
		data->bytes[address + i] = (uint8_t)(word & (uint128_t)0xFF);
		word >>= 8;
	}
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
		setinput(3 + i, (address & (1u << i)) ? sys.high() : sys.low());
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
