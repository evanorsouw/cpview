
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

		memory(uint32_t addresslines, uint32_t wordsize, const wire oe, const wire we, const wire cs) : memory("", addresslines, wordsize, oe, we, cs) {}
		memory(std::string name, uint32_t addresslines, uint32_t wordsize, const wire oe, const wire we, const wire cs);

		uint32_t addresslines() const { return getcompdata<memorydata>()->addresslines; }
		uint32_t wordsize() const { return getcompdata<memorydata>()->wordsize; }

		void setword(uint32_t address, uint64_t word) { _setword(getcompdata<memorydata>(), address, word); }
		uint64_t getword(uint32_t address) { return _getword(getcompdata<memorydata>(), address); }

		memory& setcs(const wire cs) { setinput(0, cs); return *this; }
		wire getcs() { return getinput(0); }
		memory& setoe(const wire oe) { setinput(1, oe); return *this; }
		wire getoe() { return getinput(1); }
		memory& setwe(const wire we) { setinput(2, we); return *this; }
		wire getwe() { return getinput(2); }

		memory& setaddress(vector address);
		memory& setaddress(uint32_t address);
		memory& setdata(const vector data);
		vector q() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return q(); }

	private:
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process();

		static uint32_t _getaddress(memorydata* data, systemstate* sys, componentstate* comp);
		static uint64_t _getword(memorydata* data, uint32_t address);
		static void _setword(memorydata* data, uint32_t address, uint64_t word);
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::memory& rhs)
{
	s << rhs.name();
	return s;
}

#endif
