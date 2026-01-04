
#ifndef _UDECODER_H_
#define _UDECODER_H_

#include <map>
#include <string>

#include "conditionstore.h"
#include "digitalsim.h"
#include "ucode.h"
#include "part.h"
#include "vector.h"

namespace cpview
{
	class udecoder : public sim::part
	{
	public:
		const int UCODEADDRESSLINES = 10;
		cpview::conditionstore _condstore;
		sim::memory _ucodeaddrstore;
		sim::memory _ucodestore;
		uint32_t _lastWrittenUcodeAddress;
		sim::clockedlatch _uaddr;
		sim::vectorconnector _databus;
		sim::vectorconnector _flags;
		sim::wireconnector _reset;
		sim::wireconnector _clk;
		sim::wireconnector _irq;
		sim::dff _cachedirq;
        sim::vector _addrsel;
		sim::mux _addrmux;

	public:
		udecoder(const udecoder& rhs) = default;
		udecoder(const sim::system& sys);

		udecoder& addUcodeAddress(const sim::uint128_t code, uint32_t address)
		{
            if (address < _lastWrittenUcodeAddress)
                throw new std::runtime_error("re-writing existing ucode address");
            _ucodestore.setword(_lastWrittenUcodeAddress++, code);
            return *this;
		}

		udecoder &addUcodeAddress(const ucode& code, uint32_t address)
		{
			if (address < _lastWrittenUcodeAddress)
				throw new std::runtime_error("re-writing existing ucode address");

			_lastWrittenUcodeAddress = address;
			for (uint32_t i = 0; i < code.size(); ++i)
			{
				_ucodestore.setword(_lastWrittenUcodeAddress+i, code[i]);
			}
			_lastWrittenUcodeAddress += (uint32_t)code.size();
			return *this;
		}

		udecoder& addUcodeOpcode(const ucode& code, uint8_t opcode)
		{
			if (_ucodeaddrstore.getword(opcode) != 0)
				throw new std::runtime_error("re-writing opcode ucode");

			std::cout << "opcode 0x" << std::hex << (int)opcode << ": @" << _lastWrittenUcodeAddress << "\n";
			_ucodeaddrstore.setword(opcode, _lastWrittenUcodeAddress);
			addUcodeAddress(code, _lastWrittenUcodeAddress);
			return *this;
		}

		/* @brief connect the CPU flags register */
		udecoder& setdatabus(const sim::vector& bus) { _databus = bus; return *this; }

		/* @brief connect the CPU flags register */
		udecoder& setflags(const sim::vector& flags) { _flags = flags; return *this; }

		/* @brief connect the reset input */
		udecoder& setreset(const sim::wire& reset) { _reset = reset; return *this; }

		/* @brief connect the clk input */
		udecoder& setclk(const sim::wire& clk) { _clk = clk; return *this; }

		/* @brief connect the irq input */
		udecoder& setirq(const sim::wire& irq) { _irq = irq; return *this; }

		/* @return the connected reset wire */
		sim::wire reset() const { return _reset; }

		/* @return the connected clk wire */
		sim::wire clk() const { return _clk; }

		/* @return the connected irq wire */
		sim::wire irq() const { return _irq; }

		/* @return the internal ucode address value */
		sim::vector uaddr() const { return _uaddr; }

        /* @return the next internal ucode address value */
		sim::vector uaddrnext() const { return _addrmux; }

		/* @return the decoded output for the current step */
		sim::vector ucode() const { return _ucodestore; }

		/* @return the value of the cached interrupt request */
		sim::wire cachedirq() const { return _cachedirq; }

		sim::wire busrd() const { return getUCodeWire("busrd"); }
		sim::wire buswr() const { return getUCodeWire("buswr"); }
		sim::vector addr() const { return getUCodeVector("addr"); }
		sim::vector addrinc() const { return getUCodeVector("addrinc"); }
		sim::vector addroff() const { return getUCodeVector("addroff"); }
		sim::vector srcpc() const { return getUCodeVector("srcpc"); }
		sim::vector srcsp() const { return getUCodeVector("srcsp"); }
		sim::vector srcxh() const { return getUCodeVector("srcxh"); }
		sim::vector srcxl() const { return getUCodeVector("srcxl"); }
		sim::vector srcah() const { return getUCodeVector("srcah"); }
		sim::vector srcal() const { return getUCodeVector("srcal"); }
		sim::vector srcnext() const { return getUCodeVector("srcnext"); }
		sim::vector carry() const { return getUCodeVector("carry"); }
		sim::vector func() const { return getUCodeVector("func"); }
		sim::wire aluoe() const { return getUCodeWire("aluoe"); }
		sim::vector alul() const { return getUCodeVector("alul"); }
		sim::vector alur() const { return getUCodeVector("alur"); }
		sim::wire srce() const { return getUCodeWire("srce"); }
		sim::wire srcf() const { return getUCodeWire("srcf"); }
		sim::wire load() const { return getUCodeWire("load"); }
		sim::wire nexte() const { return getUCodeWire("nexte"); }

		sim::wire enclkpch() const { return getUCodeWire("clkpch"); }
		sim::wire enclkpcl() const { return getUCodeWire("clkpcl"); }
		sim::wire enclksph() const { return getUCodeWire("clksph"); }
		sim::wire enclkspl() const { return getUCodeWire("clkspl"); }
		sim::wire enclkxh() const { return getUCodeWire("clkxh"); }
		sim::wire enclkxl() const { return getUCodeWire("clkxl"); }
		sim::wire enclkyh() const { return getUCodeWire("clkyh"); }
		sim::wire enclkyl() const { return getUCodeWire("clkyh"); }
		sim::wire enclka() const { return getUCodeWire("clka"); }
		sim::wire enclkb() const { return getUCodeWire("clkb"); }
		sim::wire enclkth() const { return getUCodeWire("clkth"); }
		sim::wire enclktl() const { return getUCodeWire("clktl"); }
		sim::wire enclknz() const { return getUCodeWire("clknz"); }
		sim::wire enclkc() const { return getUCodeWire("clkc"); }
		sim::wire enclkv() const { return getUCodeWire("clkv"); }
		sim::wire enclki() const { return getUCodeWire("clki"); }
		sim::wire enclke() const { return getUCodeWire("clke"); }
		sim::wire enclkuaddr() const { return getUCodeWire("clkuaddr"); }

	private:
		sim::vector getUCodeVector(const char* key) const;
		sim::wire getUCodeWire(const char* key) const;
	};
}

#endif
