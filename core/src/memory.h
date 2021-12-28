
#ifndef _MEMORY_H_
#define _MEMORY_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class memory : public component
	{
	public:
		struct memorydata {
			~memorydata() { delete bytes; }
			uint32_t addresslines;
			uint32_t wordsize;
			uint32_t bytesperword;
			uint8_t * bytes;
		};
	public:
		memory(const memory& rhs) = default;
		memory(system sys, uint32_t addresslines, uint32_t wordsize) : memory(sys, "", addresslines, wordsize) {}
		memory(system sys, std::string name, uint32_t addresslines, uint32_t wordsize) : memory(name, addresslines, wordsize, sys.undefined(), sys.undefined(), sys.undefined()) {}

		memory(uint32_t addresslines, uint32_t wordsize, wire oe, wire we, wire cs) : memory("", addresslines, wordsize, oe, we, cs) {}
		memory(std::string name, uint32_t addresslines, uint32_t wordsize, wire oe, wire we, wire cs)
			: component(oe.systemstate(), simtype::memory, name, 1, (1 << (addresslines-1)) + 3 + wordsize, wordsize, process())
		{
			if (wordsize < 1 || wordsize > 64)
				throw std::invalid_argument("memory wordsize='" + std::to_string(wordsize) + "' is out of range [1,64]");
			if (addresslines < 1 || addresslines > 16)
				throw std::invalid_argument("memory wordsize='" + std::to_string(wordsize) + "' is out of range [1,16]");
			auto data = new memorydata();
			data->addresslines = addresslines;
			data->wordsize = wordsize;
			data->bytesperword = (wordsize + 7) / 8;
			data->bytes = new uint8_t[data->bytesperword * (1ll << addresslines)];
			setcompdata(data);
			setinput(0, cs);
			setinput(1, oe);
			setinput(2, we);
		}

		uint32_t addresslines() const { return getcompdata<memorydata>()->addresslines; }
		uint32_t wordsize() const { return getcompdata<memorydata>()->wordsize; }

		void setword(uint32_t address, uint64_t word);
		uint64_t getword(uint32_t address);

		memory& setcs(wire cs) { setinput(0, cs); return *this; }
		wire getcs() { return getinput(0); }
		memory& setoe(wire oe) { setinput(1, oe); return *this; }
		wire getoe() { return getinput(1); }
		memory& setwe(wire we) { setinput(2, we); return *this; }
		wire getwe() { return getinput(2); }

		memory& setaddress(vector address);
		memory& setaddress(uint32_t address);
		memory& setdata(vector data);
		vector getdata() const { return getoutputvector(0, getnoutputs()); }

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto nextstable = sys->now + 1;
				auto data = (memorydata*)comp->data;
				auto cs = sys->cachedwirestates[comp->inputs[0]];
				auto oe = sys->cachedwirestates[comp->inputs[1]];
				auto we = sys->cachedwirestates[comp->inputs[2]];
				if (cs.isLow() && oe.isLow() && we.isHigh())
				{	// read
					auto address = getAddress(data, sys.get(), comp.get());
					auto word = data->bytes[address];
					for (auto i = 0u; i < data->wordsize; i++)
					{
						auto bit = word & (1ll << i);
						sys->wirestates[comp->outputs[i]].set(bit ? wirestate::high() : wirestate::low(), nextstable);
					}
				}
				else if (cs.isLow() && we.isLow() && !oe.isUndefined())
				{	// write
					auto address = getAddress(data, sys.get(), comp.get());
					auto word = 0ll;
					for (auto i = 0u; i < data->wordsize; i++)
					{
						if (sys->cachedwirestates[comp->inputs[3 + data->addresslines + i]].isHigh())
						{
							word |= 1u << i;
						}
					}
					data->bytes[address] = word;
				}
				else
				{	// chip not selected or read with outputs disabled
					for (auto i = 0u; i < comp->outputs.size(); i++)
					{
						sys->wirestates[comp->outputs[i]].set(wirestate::open(), nextstable);
					}
				}
				return nextstable;
			};
		}

		static uint32_t getAddress(memorydata *data, systemstate *sys, componentstate *comp)
		{
			auto address = 0ll;
			for (int i = 0; i < data->addresslines; i++)
			{
				if (sys->cachedwirestates[comp->inputs[3 + data->addresslines - 1 - i]].isHigh())
				{
					address |= 1 << i;
				}
			}
			return address * data->bytesperword;
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::memory& rhs)
{
	s << rhs.name();
	return s;
}

#endif
