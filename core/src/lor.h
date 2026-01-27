
#ifndef _LOR_H_
#define _LOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "element.h"
#include "gate.h"
#include "wallclock.h"

namespace sim
{
   class system;

   /* @brief logical OR operation on a vector or 2 or more wires. */
   class lor : public gate
   {
   public:
      lor(const lor& rhs) = default;

      /* @brief construct an OR on 2 wires
       * @param c1 wire1
       * @param c2 wire2
       */
      lor(const wire& c1, const wire& c2) : lor("", { c2, c1 }) {}

      /* @brief construct an OR on 2 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       */
      lor(const std::string& name, const wire& c1, const wire& c2) : lor(name, { c2, c1 }) {}

      /* @brief construct an OR on 3 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lor(const wire& c1, const wire& c2, const wire& c3) : lor("", { c3, c2, c1 }) {}

      /* @brief construct an OR on 3 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lor(const std::string& name, const wire& c1, const wire& c2, const wire& c3) : lor(name, { c3, c2, c1 }) {}

      /* @brief construct an OR on 4 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lor(const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lor("", { c4, c3, c2, c1 }) {}

      /* @brief construct an OR on 4 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lor(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lor(name, { c4, c3, c2, c1 }) {}

      /* @brief construct an unconnected OR gate with N inputs.
       * @param sys the clock system to work in
       * @param ninputs the number of inputs for this or gate
       */
      lor(sim::system& sys, uint32_t ninputs) : lor(sys, "", ninputs) {}

      /* @brief construct an unconnected OR gate with N inputs with a name.
       * @param sys the clock system to work in
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this or gate
       */
      lor(sim::system& sys, const std::string& name, uint32_t ninputs) : lor(name, sim::vector(sys, ninputs)) {}

      /* @brief construct an OR gate for a list of wires.
       * @param inputs the wires to OR
       */
      lor(const std::initializer_list<wire>& inputs) : lor("", inputs) {}

      /* @brief construct an OR gate from a list of wires with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the wires to OR
       */
      lor(const std::string& name, const std::initializer_list<wire>& inputs) : lor(name, sim::vector(inputs)) {}

      /* @brief construct an OR gate for a vector.
       * @param inputs the vector to OR
       */
      lor(const vector& inputs) : lor("", inputs) {}

      /* @brief construct an OR gate for a vector with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to OR
       */
      lor(const std::string& name, const vector& inputs);

   private:
      /* @brief processing function executed by the simulation engine for this element */
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC();
   };
}

inline sim::lor::lor(const std::string& name, const vector& inputs)
   : gate(inputs.system(), name, 1, inputs.size(), 1, "or", process(), generateC())
{
   _setinputs(inputs);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::lor::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto newstate = sys->getwirestate(element->inputs[0]);
         for (auto i = 1u; i < element->inputs.size(); i++)
         {
            newstate = newstate.ored(sys->getwirestate(element->inputs[i]));
         }
         auto state = sys->getwirestate(element->outputs[0]);
         if (state.transitionCleared() != newstate.transitionCleared())
         {
            auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
            sys->setwirestate(element->outputs[0], newstate, nextstable);
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::lor::generateC()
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
            std::string source = "set(" + std::to_string(element->outputs[0]) + ",";
            for (auto i = 0u; i < element->inputs.size(); ++i)
            {
               if (i > 0)
                  source += "|";
               source += "get(" + std::to_string(element->inputs[i]) + ")";
            }
            source += ");";
            return gencdata{0, source};
         }
      }
      return gencdata{};
   };
}

#endif
