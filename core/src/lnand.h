
#ifndef _LNAND_H_
#define _LNAND_H_

#include <memory>
#include <string>

#include "codegen.h"
#include "gate.h"

namespace sim
{
   class system;

   /* @brief logical NAND operation on a vector or 2 or more wires. */
   class lnand : public gate
   {
   public:
      lnand(const lnand& rhs) = default;

      /* @brief construct an NAND on 2 wires
       * @param c1 wire1
       * @param c2 wire2
       */
      lnand(const wire& c1, const wire& c2) : lnand("", { c2, c1 }) {}

      /* @brief construct an NAND on 2 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       */
      lnand(const std::string& name, const wire& c1, const wire& c2) : lnand(name, { c2, c1 }) {}

      /* @brief construct an NAND on 3 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lnand(const wire& c1, const wire& c2, const wire& c3) : lnand("", { c3, c2, c1 }) {}

      /* @brief construct an NAND on 3 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      lnand(const std::string& name, const wire& c1, const wire& c2, const wire& c3) : lnand(name, { c3, c2, c1 }) {}

      /* @brief construct an NAND on 4 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lnand(const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lnand("", { c4, c3, c2, c1 }) {}

      /* @brief construct an NAND on 4 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      lnand(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lnand(name, { c4, c3, c2, c1 }) {}

      /* @brief construct an unconnected NAND gate with N inputs.
       * @param sys the clock system to work in
       * @param ninputs the number of inputs for this NAND gate
       */
      lnand(sim::system& sys, uint32_t ninputs) : lnand(sys, "", ninputs) {}

      /* @brief construct an unconnected NAND gate with N inputs with a name.
       * @param sys the clock system to work in
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this NAND gate
       */
      lnand(sim::system& sys, const std::string& name, uint32_t ninputs) : lnand(name, sim::vector(sys, ninputs)) {}

      /* @brief construct an NAND gate for a list of wires.
       * @param inputs the wires to NAND
       */
      lnand(const std::initializer_list<wire>& inputs) : lnand("", inputs) {}

      /* @brief construct an NAND gate from a list of wires with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this NAND gate
       */
      lnand(const std::string& name, const std::initializer_list<wire>& inputs) : lnand(name, sim::vector(inputs)) {}

      /* @brief construct an NAND gate for a vector.
       * @param inputs the vector to NAND
       */
      lnand(const vector& inputs) : lnand("", inputs) {}

      /* @brief construct an NAND gate for a vector with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to NAND
       */
      lnand(const std::string& name, const vector& inputs);

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC();
      static sim::gencdata generateIRTree(const sim::elementstate*);
   };
}

inline sim::lnand::lnand(const std::string& name, const vector& inputs)
   : gate(inputs.system(), name, 1, inputs.size(), 1, "nand", process(), generateC())
{
   _setinputs(inputs);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::lnand::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto newstate = sys->getwirestate(element->inputs[0]);
         for (auto i = 1u; i < element->inputs.size(); i++)
         {
            newstate = newstate.anded(sys->getwirestate(element->inputs[i]));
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

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::lnand::generateC()
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
      };
}


inline sim::gencdata sim::lnand::generateIRTree(const sim::elementstate* element)
{
   std::vector<codegen::ExprPtr> inputs;
   std::for_each(element->inputs.begin(), element->inputs.end(), [&](uint32_t id) {
      inputs.push_back(std::make_shared<codegen::GetExpr>(id));
   });
   codegen::ExprPtr expr = std::make_shared<codegen::AndExpr>(inputs);
   expr = std::make_shared<codegen::NotExpr>(expr);
   auto stmt = std::make_shared<codegen::SetStmt>(element->outputs[0], expr);
   return gencdata{ 0, stmt };
}

#endif
