
#ifndef _CLOCK_H_
#define _CLOCK_H_

#include <cstdint>
#include <string>

#include "element.h"

namespace sim
{
   class system;

   /* @brief represents a clock whos output toggles periodically
    * based on its interval. As example an interval of 100 will
    * means a clock-cycle every 100 ticks, 50 low, 50 high.
    * An uneven clock count with result in high state that is
    * 1 tick longer than the low state.
    */
   class clock : public element
   {
   public:
      /* @brief copy constructor */
      clock(const clock& rhs) = default;

      /* @brief construct instance for a system
       * @param sys the system this device is part of
       * @param interval the nmber of clock ticks per clock cycle.
       */
      clock(sim::system& sys, uint32_t interval) : clock(sys, "", interval) {}

      /* @brief construct instance for a system and interval with a name
       * @param sys the system this device is part of
       * @param name the symbolic name of this instance for reporting purposes
       * @param interval the nmber of clock ticks per clock cycle.
       */
      clock(sim::system& sys, const std::string& name, uint32_t interval);

      /* @return the clock output */
      operator wire() const { return q(); }
      wire q() const { return _getoutput(0); }

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

inline sim::clock::clock(sim::system& sys, const std::string& name, std::uint32_t interval)
   : element(sys.state(), name, std::max(2u, interval), 0, 1, "clock", process(), generateC())
{
   sys.setwirestate(_getoutput(0), wirestate::low());
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::clock::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto ticksinside = sys->now().ticks() % element->latency;
         auto phase = (ticksinside >= (element->latency / 2));
         auto nextstate = phase ? wirestate::low() : wirestate::high();
         auto state = sys->getwirestate(element->outputs[0]);
         if (state.logicstate() != nextstate.logicstate())
         {
            auto nextstable = (sys->now() - ticksinside) + (phase ? element->latency : element->latency / 2);
            sys->setwirestate(element->outputs[0], nextstate, nextstable);
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::clock::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::TypeCode:
      case genclass::Vars:
      case genclass::InitCode:
      case genclass::Code:
         return gencdata{};
      }
      return gencdata{};
   };
}

#endif
