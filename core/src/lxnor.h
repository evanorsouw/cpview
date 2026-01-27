
#ifndef _LXNOR_H_
#define _LXNOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "element.h"
#include "gate.h"
#include "wallclock.h"

namespace sim
{
   class system;

   /* @brief logical XNOR operation on a vector XNOR 2 XNOR more wires. */
   class lxnor : public gate
   {
   public:
      lxnor(const lxnor& rhs) = default;

      /* @brief construct an XNOR on 2 wires
       * @param c1 wire1
       * @param c2 wire2
       */
      lxnor(const wire& c1, const wire& c2) : lxnor("", { c2, c1 }) {}

      /* @brief construct an XNOR on 2 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       */
      lxnor(const std::string& name, const wire& c1, const wire& c2) : lxnor(name, { c2, c1 }) {}

      /* @brief construct an XNOR on 3 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lxnor(const wire& c1, const wire& c2, const wire& c3) : lxnor("", { c3, c2, c1 }) {}

      /* @brief construct an XNOR on 3 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lxnor(const std::string& name, const wire& c1, const wire& c2, const wire& c3) : lxnor(name, { c3, c2, c1 }) {}

      /* @brief construct an XNOR on 4 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lxnor(const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lxnor("", { c4, c3, c2, c1 }) {}

      /* @brief construct an XNOR on 4 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lxnor(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lxnor(name, { c4, c3, c2, c1 }) {}

      /* @brief construct an unconnected XNOR gate with N inputs.
       * @param sys the clock system to work in
       * @param ninputs the number of inputs for this XNOR gate
       */
      lxnor(sim::system& sys, uint32_t ninputs) : lxnor(sys, "", ninputs) {}

      /* @brief construct an unconnected XNOR gate with N inputs with a name.
       * @param sys the clock system to work in
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this XNOR gate
       */
      lxnor(sim::system& sys, const std::string& name, uint32_t ninputs) : lxnor(name, sim::vector(sys, ninputs)) {}

      /* @brief construct an XNOR gate for a list of wires.
       * @param inputs the wires to XNOR
       */
      lxnor(const std::initializer_list<wire>& inputs) : lxnor("", inputs) {}

      /* @brief construct an XNOR gate from a list of wires with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this XNOR gate
       */
      lxnor(const std::string& name, const std::initializer_list<wire>& inputs) : lxnor(name, sim::vector(inputs)) {}

      /* @brief construct an XNOR gate for a vector.
       * @param inputs the vector to XNOR
       */
      lxnor(const vector& inputs) : lxnor("", inputs) {}

      /* @brief construct an XNOR gate for a vector with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to XNOR
       */
      lxnor(const std::string& name, const vector& inputs);

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC();
   };
}

inline sim::lxnor::lxnor(const std::string& name, const vector& inputs)
   : gate(inputs.system(), name, 1, inputs.size(), 1, "xnor", process(), generateC())
{
   _setinputs(inputs);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::lxnor::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto newstate = sys->getwirestate(element->inputs[0]);
         for (auto i = 1u; i < element->inputs.size(); i++)
         {
            newstate = newstate.xored(sys->getwirestate(element->inputs[i]));
         }
         newstate = newstate.inverted();
         auto state = sys->getwirestate(element->outputs[0]);
         if (state.transitionCleared() != newstate.transitionCleared())
         {
            auto nextstable = sys->now() + element->latency + (rand() % sys->fluctuation());
            sys->setwirestate(element->outputs[0], newstate, nextstable);
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::lxnor::generateC()
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::TypeCode:
      case genclass::Vars:
      case genclass::InitCode:
         return gencdata{};
      case genclass::Code:
         {
            std::string source = "set(" + std::to_string(element->outputs[0]) + ",1-(";
            for (auto i = 0u; i < element->inputs.size(); ++i)
            {
               if (i > 0)
                  source += "^";
               source += "get(" + std::to_string(element->inputs[i]) + ")";
            }
            source += "));";
            return gencdata{0, source};
         }
      }
      return gencdata{};
   };
}

#endif
