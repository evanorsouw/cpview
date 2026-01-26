
#ifndef _RESET_H_
#define _RESET_H_

#include "clock.h"
#include "element.h"

namespace sim
{
   /* @brief class that implements an active-low reset that holds for a configurable
    * amount of time .
    */
   class reset : public element
   {
   public:
      reset(const reset& rhs) = default;

      /* @brief create an instance that is low for an amount of clocks
       * @param sys the system this clock belong to
       * @param delay the amount of clocks after which the reset is de-asserted
       */
      reset(sim::system& sys, uint32_t delay) : reset(sys, "", delay) {}

      /* @brief create an instance with a name that is low for an amount of clocks
       * @param sys the system this clock belong to
       * @param synbolic name for diagnostic purposes.
       * @param delay the amount of clocks after which the reset is de-asserted
       */
      reset(sim::system& sys, const std::string& name, uint32_t delay);

      /* @returns the output state of the reset signal (low = active reset) */
      wire q() const { return _getoutput(0); }

      /* @returns the output state of the reset signal (low = active reset) */
      operator wire() const { return q(); }
   };
}

inline sim::reset::reset(sim::system& sys, const std::string& name, uint32_t delay)
   : element(sys.state(), name, delay, 0, 1, "reset", process(), generateC())
{
   auto out = _getoutput(0);
   setwirestate(out, wirestate::low());
   setwirestate(out, wirestate::high(), delay);
}

#endif

