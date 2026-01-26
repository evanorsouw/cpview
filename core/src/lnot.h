
#ifndef _LNOT_H_
#define _LNOT_H_

#include <string>

#include "element.h"
#include "gate.h"
#include "systemstate.h"

namespace sim
{
   /* @brief logical NOT operation on a wire.*/
   class lnot : public gate
   {
   public:
      lnot(const lnot& rhs) = default;

      /* @brief construct an instance
       * @param w the wire to invert
       */
      lnot(const wire& w) : lnot("", w) {}

      /* @brief construct an instance with a name
       * @param name the symbolic name for diagnostic purposes.
       * @param w the wire to invert
       */
      lnot(const std::string& name, const wire& w);

   private:
      std::function<void(systemstate*, const elementstate*)> process();
   };
}

inline sim::lnot::lnot(const std::string& name, const wire& w)
   : gate(w.system(), name, 1, 1, 1, "not", process(), generateC())
{
   _setinputs({ w });
}

inline std::function<void(sim::systemstate*, const sim::elementstate*)> sim::lnot::process()
{
   return [](systemstate* sys, const elementstate* element)
      {
         auto newstate = sys->getwirestate(element->inputs[0]).inverted();
         auto state = sys->getwirestate(element->outputs[0]);
         if (state.transitionCleared() != newstate.transitionCleared())
         {
            auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
            sys->setwirestate(element->outputs[0], newstate, nextstable);
         }
      };
}

#endif
