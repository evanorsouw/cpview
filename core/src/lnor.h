
#ifndef _LNOR_H_
#define _LNOR_H_

#include <memory>
#include <string>

#include "codegen.h"
#include "gate.h"

namespace sim
{
   class system;

   /* @brief logical OR operation on a vector or 2 or more wires. */
   class lnor : public gate
   {
   public:
      lnor(const lnor& rhs) = default;

      /* @brief construct an OR on 2 wires
       * @param c1 wire1
       * @param c2 wire2
       */
      lnor(const wire& c1, const wire& c2) : lnor("", { c2, c1 }) {}

      /* @brief construct an OR on 2 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       */
      lnor(const std::string& name, const wire& c1, const wire& c2) : lnor(name, { c2, c1 }) {}

      /* @brief construct an OR on 3 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lnor(const wire& c1, const wire& c2, const wire& c3) : lnor("", { c3, c2, c1 }) {}

      /* @brief construct an OR on 3 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lnor(const std::string& name, const wire& c1, const wire& c2, const wire& c3) : lnor(name, { c3, c2, c1 }) {}

      /* @brief construct an OR on 4 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lnor(const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lnor("", { c4, c3, c2, c1 }) {}

      /* @brief construct an OR on 4 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lnor(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lnor(name, { c4, c3, c2, c1 }) {}

      /* @brief construct an unconnected OR gate with N inputs.
       * @param sys the clock system to work in
       * @param ninputs the number of inputs for this OR gate
       */
      lnor(sim::system& sys, uint32_t ninputs) : lnor(sys, "", ninputs) {}

      /* @brief construct an unconnected OR gate with N inputs with a name.
       * @param sys the clock system to work in
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this OR gate
       */
      lnor(sim::system& sys, const std::string& name, uint32_t ninputs) : lnor(name, sim::vector(sys, ninputs)) {}

      /* @brief construct an OR gate for a list of wires.
       * @param inputs the wires to OR
       */
      lnor(const std::initializer_list<wire>& inputs) : lnor("", inputs) {}

      /* @brief construct an OR gate from a list of wires with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this OR gate
       */
      lnor(const std::string& name, const std::initializer_list<wire>& inputs) : lnor(name, sim::vector(inputs)) {}

      /* @brief construct an OR gate for a vector.
       * @param inputs the vector to OR
       */
      lnor(const vector& inputs) : lnor("", inputs) {}

      /* @brief construct an OR gate for a vector with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to OR
       */
      lnor(const std::string& name, const vector& inputs);

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC();
      static sim::gencdata generateIRTree(const sim::elementstate*);
   };
}

inline sim::lnor::lnor(const std::string& name, const vector& inputs)
   : gate(inputs.system(), name, 1, inputs.size(), 1, "nor", process(), generateC())
{
   _setinputs(inputs);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::lnor::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto newstate = sys->getwirestate(element->inputs[0]);
         for (auto i = 1u; i < element->inputs.size(); i++)
         {
            newstate = newstate.ored(sys->getwirestate(element->inputs[i]));
         }
         newstate = newstate.inverted();
         auto state = sys->getwirestate(element->outputs[0]);
         if (state.transitionCleared() != newstate.transitionCleared())
         {
            auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
            sys->setwirestate(element->outputs[0], newstate, nextstable);
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::lnor::generateC()
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
      };
}

inline sim::gencdata sim::lnor::generateIRTree(const sim::elementstate* element)
{
   std::vector<codegen::ExprPtr> inputs;
   std::for_each(element->inputs.begin(), element->inputs.end(), [&](uint32_t id) {
      inputs.push_back(std::make_shared<codegen::GetExpr>(id));
      });
   codegen::ExprPtr expr = std::make_shared<codegen::OrExpr>(inputs);
   expr = std::make_shared<codegen::NotExpr>(expr);
   auto stmt = std::make_shared<codegen::SetStmt>(element->outputs[0], expr);
   return gencdata{ 0, stmt };
}

#endif
