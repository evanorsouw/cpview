
#ifndef _CPU_H_
#define _CPU_H_

#include <vector>
#include <string>

#include "bus.h"
#include "part.h"
#include "vector.h"
#include "udecoder.h"

namespace cpview
{
   class cpu : public sim::part
   {
   public:
      enum internal {
         CYCLES,
         BASEADDR,
         NEXTADD,
         NEXTADDR,
         ADDROFF,
         ALUL,
         ALU,
         CIN,
         COUT,
         VOUT,
         PC,
         SP,
         T1,
         T2,
         X,
         Y,
         A,
         FLAGS
      };
   private:
      cpview::udecoder _udecoder;
      sim::bus _databus;
      sim::driver _addrbus;
      sim::wire _rd;
      sim::wire _wr;
      std::vector<sim::vector> _internals;
      sim::wire _clk;

   public:
      cpu(const cpu& rhs) = default;
      cpu(const sim::system& sys, const std::string ucode);

      /* @brief connect the active-low reset input */
      cpu& setreset(const sim::wire& reset) { _udecoder.setreset(reset); return *this; }
      sim::wire reset() const { return _udecoder.reset(); }

      /* @brief connect the clk input */
      cpu& setclk(const sim::wire& clk) { _clk = clk;  _udecoder.setclk(clk); return *this; }
      sim::wire clk() const { return _clk; }

      /* @brief connect the active-low irq input */
      cpu& setirq(const sim::wire& irq) { _udecoder.setirq(irq); return *this; }
      sim::wire irq() const { return _udecoder.irq(); }

      const cpview::udecoder& udecoder() const { return _udecoder; }
      sim::vector addrbus() const { return _addrbus; }
      sim::bus databus() const { return _databus; }

      /* @return the active-high bus-read signal */
      sim::wire rd() const { return _rd; }

      /* @return the active-high bus-write signal */
      sim::wire wr() const { return _wr; }

      /* @returns the state of the load ucode signal */
      bool load() const { return _udecoder.load().state().isLogicHigh(); }

      sim::vector cycles() const { return _internals[internal::CYCLES]; }
      sim::vector baseaddr() const { return _internals[internal::BASEADDR]; }
      sim::vector nextadd() const { return _internals[internal::NEXTADD]; }
      sim::vector nextaddr() const { return _internals[internal::NEXTADDR]; }
      sim::vector addroff() const { return _internals[internal::ADDROFF]; }
      sim::vector alul() const { return _internals[internal::ALUL]; }
      sim::vector alu() const { return _internals[internal::ALU]; }
      sim::vector cin() const { return _internals[internal::CIN]; }
      sim::vector cout() const { return _internals[internal::COUT]; }
      sim::vector vout() const { return _internals[internal::VOUT]; }
      sim::vector pc() const { return _internals[internal::PC]; }
      sim::vector sp() const { return _internals[internal::SP]; }
      sim::vector t1() const { return _internals[internal::T1]; }
      sim::vector t2() const { return _internals[internal::T2]; }
      sim::vector x() const { return _internals[internal::X]; }
      sim::vector y() const { return _internals[internal::Y]; }
      sim::vector a() const { return _internals[internal::A]; }
      sim::vector flags() const { return _internals[internal::FLAGS]; }

   private:
      void buildCPULogic();
      void addUCode(const std::string json);
   };
}

#endif
