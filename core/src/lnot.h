
#ifndef _LNOT_H_
#define _LNOT_H_

#include <string>

#include "codegen.h"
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
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC();
      static sim::gencdata generateIRTree(const sim::elementstate*);
   };
}

inline sim::lnot::lnot(const std::string& name, const wire& w)
   : gate(w.system(), name, 1, 1, 1, "not", process(), generateC())
{
   _setinputs({ w });
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::lnot::process()
{
   return [](systemstate* sys, elementstate* element)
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

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::lnot::generateC()
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
      };
}

inline sim::gencdata sim::lnot::generateIRTree(const sim::elementstate* element)
{
   auto input = std::make_shared<codegen::GetExpr>(element->inputs[0]);
   auto expr = std::make_shared<codegen::NotExpr>(input);
   auto stmt = std::make_shared<codegen::SetStmt>(element->outputs[0], expr);
   return gencdata{0, stmt};
}

#endif
