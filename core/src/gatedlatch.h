
#ifndef _GATEDLATCH_H_
#define _GATEDLATCH_H_

#include <memory>
#include <string>

#include "codegen.h"
#include "element.h"

namespace sim
{
   class system;

   /* @brief a latch memory element that takes over its inputs as outputs
    * while the enable is high. When enable is low, the changes in inputs
    * have no effect of the output. A latch has a fixed size after
    * construction. The latch can be reset (all bits cleared) by setting
    * the reset input high. Reset takes precedence over enable.
    * Both enable and reset must be connected otherwise all outputs will
    * be undefined.
    */
   class gatedlatch : public element
   {
   public:
      /* @brief copy constructor */
      gatedlatch(const gatedlatch& rhs) = default;

      /* @brief construct instance for a system of given size.
       * @param sys the system this device is part of
       * @param n the number of bits in this latch
       */
      gatedlatch(const sim::system& sys, uint32_t n) : gatedlatch(sys, "", n) {}

      /* @brief construct instance for a system of given size.
       * @param sys the system this device is part of
       * @param name the symbolic name of this instance for reporting purposes
       * @param n the number of bits in this latch
       */
      gatedlatch(const sim::system& sys, const std::string& name, uint32_t n) : gatedlatch(name, n, sys.undefined(), sys.undefined()) {}

      /* @brief construct instance for a system of given size.
       * @param n the number of bits in this latch
       * @param enable the wire used as enable input
       * @param reset the wire used as reset input
       */
      gatedlatch(uint32_t n, const wire& enable, const wire& reset) : gatedlatch("", n, enable, reset) {}

      /* @brief construct instance for a system of given size.
       * @param name the symbolic name of this instance for reporting purposes
       * @param n the number of bits in this latch
       * @param enable the wire used as enable input
       * @param reset the wire used as reset input
       */
      gatedlatch(const std::string& name, uint32_t n, const wire& enable, const wire& reset) : gatedlatch(name, sim::vector(enable.system(), n), enable, reset) {}

      /* @brief construct instance from a vector.
       * @param inputs the vector to use as input.
       */
      gatedlatch(const vector& inputs) : gatedlatch("", inputs, inputs.system().undefined(), inputs.system().undefined()) {}

      /* @brief construct instance for a system of given size.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to use as input.
       */
      gatedlatch(const std::string& name, const vector& inputs) : gatedlatch(name, inputs, inputs.system().undefined(), inputs.system().undefined()) {}

      /* @brief construct instance for a system of given size.
       * @param inputs the vector to use as input.
       * @param enable the wire used as enable input
       * @param reset the wire used as reset input
       */
      gatedlatch(const vector& inputs, const wire& enable, const wire& reset) : gatedlatch("", inputs, enable, reset) {}

      /* @brief construct instance for a system of given size.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to use as input.
       * @param enable the wire used as enable input
       * @param reset the wire used as reset input
       */
      gatedlatch(const std::string& name, const vector& inputs, const wire& enable, const wire& reset);

      /* @brief Assign a vector as inputs for this latch
       * @param rhs the vevtor to use as inputs
       */
      gatedlatch& setin(const vector& inputs);

      /* @return the vector used as input */
      vector in() const { return _getinputvector(2, getnoutputs()); }

      /* @brief assign a wire used as enable
       * @param enable the wire used as enable input
       */
      gatedlatch& setenable(const wire& enable);

      /* @return the wire used as enable input */
      wire enable() const { return _getinput(0); }

      /* @brief assign a wire used as reset
       * @param reset the wire used as reset input
       */
      gatedlatch& setreset(const wire& reset);

      /* @return the wire used as reset input */
      wire reset() const { return _getinput(1); }

      /* @brief get the output of this latch as a vector. */
      vector q() const { return _getoutputvector(0, getnoutputs()); }

      /* @brief cast-way of getting to the output */
      operator vector() const { return q(); }

      /* @returns the number of inputs on this latch */
      std::uint32_t size() const { return getnoutputs(); }

      /* @param idx 0-based index of the output
       * @returns the wire representing the selected outout of this latch
       */
      wire operator[](int idx) const { return _getoutput(idx); }

      VECTOR_EXTENSIONS_DECL()

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
      static sim::gencdata generateIRTree(const sim::elementstate* element);
   };
}

inline sim::gatedlatch::gatedlatch(const std::string& name, const vector& inputs, const wire& enable, const wire& reset)
   : element(enable.system().state(), name, 1, inputs.size() + 2, inputs.size(), "gatedlatch", process(), generateC())
{
   setreset(reset);
   setenable(enable);
   setin(inputs);
}

inline sim::gatedlatch& sim::gatedlatch::setin(const sim::vector& inputs)
{
   if (inputs.size() != getnoutputs())
      throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
   for (auto i = 0u; i < inputs.size(); i++)
   {
      _setinput(i + 2, inputs[i]);
   }
   return *this;
}

inline sim::gatedlatch& sim::gatedlatch::setenable(const wire& enable)
{
   _setinput(0, enable);
   return *this;
}

inline sim::gatedlatch& sim::gatedlatch::setreset(const wire& reset)
{
   _setinput(1, reset);
   return *this;
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::gatedlatch::process()
{
   return [](systemstate* sys, elementstate* element)
      {
         auto newstable = sys->now() + element->latency + rand() % sys->fluctuation();
         auto enable = sys->getwirestate(element->inputs[0]);
         auto reset = sys->getwirestate(element->inputs[1]);
         if (enable.isLogicUndefined() || reset.isLogicUndefined())
         {
            auto nextstate = wirestate::undefined();
            for (auto i = 0u; i < element->outputs.size(); i++)
            {
               auto state = sys->getwirestate(element->outputs[i]);
               if (state.logicstate() != nextstate.logicstate())
               {
                  sys->setwirestate(element->outputs[i], nextstate, newstable);
               }
            }
         }
         else if (reset.isLogicHigh())
         {
            auto nextstate = wirestate::low();
            for (auto i = 0u; i < element->outputs.size(); i++)
            {
               auto state = sys->getwirestate(element->outputs[i]);
               if (state.logicstate() != nextstate.logicstate())
               {
                  sys->setwirestate(element->outputs[i], nextstate, newstable);
               }
            }
         }
         else if (enable.isLogicHigh())
         {
            for (auto i = 0u; i < element->outputs.size(); i++)
            {
               auto state = sys->getwirestate(element->outputs[i]);
               auto nextstate = sys->getwirestate(element->inputs[2 + i]);
               if (state.logicstate() != nextstate.logicstate())
               {
                  sys->setwirestate(element->outputs[i], nextstate, newstable);
               }
            }
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::gatedlatch::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
   };
}

inline sim::gencdata sim::gatedlatch::generateIRTree(const sim::elementstate* element)
{
   std::vector<codegen::StmtPtr> resetStmts;
   for (auto i = element->outputs.size(); i-- > 0;)
   {
      resetStmts.push_back(std::make_shared<codegen::SetStmt>(
         element->outputs[i], std::make_shared<codegen::ConstExpr>(0)));
   }
   auto resetBlock = std::make_shared<codegen::Block>(resetStmts);

   std::vector<codegen::StmtPtr> enableStmts;
   for (auto i = element->outputs.size(); i-- > 0;)
   {
      enableStmts.push_back(std::make_shared<codegen::SetStmt>(
         element->outputs[i], std::make_shared<codegen::GetExpr>(element->inputs[i + 2])));
   }
   auto enableBlock = std::make_shared<codegen::Block>(enableStmts);

   auto enableCond = std::make_shared<codegen::GetExpr>(element->inputs[0]);
   auto resetCond = std::make_shared<codegen::GetExpr>(element->inputs[1]);
   auto elseStmt = std::make_shared<codegen::IfStmt>(enableCond, enableBlock);
   auto stmt = std::make_shared<codegen::IfStmt>(resetCond, resetBlock, elseStmt);

   return gencdata{0, stmt};
}

VECTOR_EXTENSIONS_IMPL(sim::gatedlatch)

#endif
