
#ifndef _MEMORY_H_
#define _MEMORY_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "uint128.h"
#include "wallclock.h"

namespace sim
{
	class system;
	
	/* @brief memory object that can have at most 64 datalines and 64 address lines
	 * the total amount of memory may not exceed 16Mb.
	 * The memory is addressed by address lines and controlled via the normal
	 * CS, OE and WE lines.
	 * As with real memory chips, the datalines are either input, output or floating 
	 * depending on the control lines.
	 */
	class memory : public component
	{
	private:
		struct memorydata : public componentdata {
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

		void setword(uint32_t address, uint128_t word) { setword(address, { word }); }
		void setword(uint32_t address, uint128_t w1, uint128_t w2) { setword(address, { w1,w2 }); };
		void setword(uint32_t address, uint128_t w1, uint128_t w2, uint128_t w3) { setword(address, { w1,w2,w3 }); };
		void setword(uint32_t address, uint128_t w1, uint128_t w2, uint128_t w3, uint128_t w4) { setword(address, { w1,w2,w3,w4 }); };
		void setword(uint32_t address, uint128_t w1, uint128_t w2, uint128_t w3, uint128_t w4, uint128_t w5) { setword(address, { w1,w2,w3,w4,w5 }); };
		void setword(uint32_t address, std::initializer_list<uint128_t> words);
		uint128_t getword(uint32_t address) const { return _getword(getcompdata<memorydata>(), address); }

		/* @brief connect the active-low cs wire 
		 * @param cs when low, memory becomes active
		 */
		memory& setcs(const wire cs) { setinput(0, cs); return *this; }
		wire getcs() { return getinput(0); }

		/* @brief connect the active-low oe wire
		 * @param oe when low, memory goes into read mode
		 */
		memory& setoe(const wire oe) { setinput(1, oe); return *this; }
		wire getoe() { return getinput(1); }

		/* @brief connect the active-low we wire
		 * @param we when low, memory goes into write mode
		 */
		memory& setwe(const wire we) { setinput(2, we); return *this; }
		wire getwe() { return getinput(2); }

		memory& setaddress(vector address);
		memory& setaddress(uint32_t address);
		memory& setdata(const vector data);
		vector q() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return q(); }

	private:
		std::function<void(systemstate *, const componentstate *)> process();

		static std::optional<uint64_t> _getaddress(memorydata* data, systemstate* sys, const componentstate* comp);
		static uint128_t _getword(memorydata* data, uint64_t address);
		static void _setword(memorydata* data, uint64_t address, uint128_t word);
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::memory& rhs)
{
	s << rhs.name();
	return s;
}

#endif
