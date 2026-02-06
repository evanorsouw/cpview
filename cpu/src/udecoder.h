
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
      const int VECTOR_RESET = 0;
      const int VECTOR_IRQ = 8;
      const int VECTOR_ILLEGAL = 16;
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
      sim::wireconnector _isr;
      sim::vector _addrsel;
      sim::mux _addrmux;

   public:
      udecoder(const udecoder& rhs) = default;
      udecoder(const sim::system& sys);

      udecoder& addUcodeAddress(const uint64_t code, uint32_t address)
      {
         if (address < _lastWrittenUcodeAddress)
            throw new std::runtime_error("re-writing existing ucode address");
         _ucodestore.setword(_lastWrittenUcodeAddress++, code);
         return *this;
      }

      udecoder& addUcodeAddress(const std::vector<uint64_t> ucode, uint32_t address)
      {
         if (address < _lastWrittenUcodeAddress)
            throw new std::runtime_error("re-writing existing ucode address");

         _lastWrittenUcodeAddress = address;
         for (uint32_t i = 0; i < ucode.size(); ++i)
         {
            _ucodestore.setword(_lastWrittenUcodeAddress + i, ucode[i]);
         }
         _lastWrittenUcodeAddress += (uint32_t)ucode.size();
         return *this;
      }

      udecoder& addUcodeOpcode(const std::vector<uint64_t> ucode, uint8_t opcode)
      {
         if (_ucodeaddrstore.getword(opcode) != VECTOR_ILLEGAL)
            throw new std::runtime_error("re-definition of opcode='" + std::to_string(opcode) + "'");

         _ucodeaddrstore.setword(opcode, _lastWrittenUcodeAddress);
         addUcodeAddress(ucode, _lastWrittenUcodeAddress);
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

      /* @return the connected active-low reset wire */
      sim::wire reset() const { return _reset; }

      /* @return the connected clk wire */
      sim::wire clk() const { return _clk; }

      /* @return the connected active-low irq wire */
      sim::wire irq() const { return _irq; }

      /* @return the internal ucode address value */
      sim::vector uaddr() const { return _uaddr; }

      /* @return the next internal ucode address value */
      sim::vector uaddrnext() const { return _addrmux; }

      /* @return the decoded output for the current step */
      sim::vector ucode() const { return _ucodestore; }

      /* @return the flags-based condition indicator */
      sim::wire cond() const { return _condstore.q(); }

      sim::wire busrd() const { return getUCodeWire("busrd"); }
      sim::wire buswr() const { return getUCodeWire("buswr"); }
      sim::vector addr() const { return getUCodeVector("addr"); }
      sim::vector addrinc() const { return getUCodeVector("addrinc"); }
      sim::vector addroff() const { return getUCodeVector("addroff"); }
      sim::vector srcpc() const { return getUCodeVector("srcpc"); }
      sim::vector srcsp() const { return getUCodeVector("srcsp"); }
      sim::vector srcxy() const { return getUCodeVector("srcxy"); }
      sim::vector srct2() const { return getUCodeVector("srct2"); }
      sim::vector srcat() const { return getUCodeVector("srcat"); }
      sim::vector srcnext() const { return getUCodeVector("srcnext"); }
      sim::vector carry() const { return getUCodeVector("carry"); }
      sim::vector func() const { return getUCodeVector("func"); }
      sim::wire aluoe() const { return getUCodeWire("aluoe"); }
      sim::vector alul() const { return getUCodeVector("alul"); }
      sim::wire srce() const { return getUCodeWire("srce"); }
      sim::wire srcf() const { return getUCodeWire("srcf"); }
      sim::vector srcz() const { return getUCodeVector("srcz"); }
      sim::wire load() const { return getUCodeWire("load"); }
      sim::wire nxte() const { return getUCodeWire("nxte"); }
      sim::vector ujmp() const { return getUCodeVector("ujmp"); }

      sim::wire enclkpch() const { return getUCodeWire("clkpch") & !_isr; }
      sim::wire enclkpcl() const { return getUCodeWire("clkpcl") & !_isr; }
      sim::wire enclksph() const { return getUCodeWire("clksph"); }
      sim::wire enclkspl() const { return getUCodeWire("clkspl"); }
      sim::wire enclkxh() const { return getUCodeWire("clkxh"); }
      sim::wire enclkxl() const { return getUCodeWire("clkxl"); }
      sim::wire enclkyh() const { return getUCodeWire("clkyh"); }
      sim::wire enclkyl() const { return getUCodeWire("clkyl"); }
      sim::wire enclka() const { return getUCodeWire("clka"); }
      sim::wire enclkth1() const { return getUCodeWire("clkth1"); }
      sim::wire enclkth2() const { return getUCodeWire("clkth2"); }
      sim::wire enclktl() const { return getUCodeWire("clktl"); }
      sim::wire enclkz() const { return getUCodeWire("clkz"); }
      sim::wire enclkn() const { return getUCodeWire("clkn"); }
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
