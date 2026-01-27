
#ifndef _CLOCKEDLATCH_H_
#define _CLOCKEDLATCH_H_

#include <cstdint>
#include <memory>
#include <string>

#include "codegen.h"
#include "element.h"
#include "extensions.h"

namespace sim
{

   /* @brief a latch memory element that takes over its inputs as outputs
    * on a rising clock edge. A latch has a fixed size after
    * construction.
    */
   class clockedlatch : public element
   {
   public:
      /* @brief copy constructor */
      clockedlatch(const clockedlatch& rhs) = default;

      /* @brief construct instance for a system of given size.
       * @param sys the system this device is part of
       * @param n the number of bits in this latch
       */
      clockedlatch(const sim::system& sys, std::uint32_t n) : clockedlatch(sys, "", n) {}

      /* @brief construct instance for a system of given size.
       * @param sys the system this device is part of
       * @param name the symbolic name of this instance for reporting purposes
       * @param n the number of bits in this latch
       */
      clockedlatch(const sim::system& sys, const std::string& name, std::uint32_t n) : clockedlatch(name, n, sys.undefined()) {}

      /* @brief construct instance for a system of given size.
       * @param n the number of bits in this latch
       * @param clk the wire used as clock input
       */
      clockedlatch(std::uint32_t n, const wire& clk) : clockedlatch("", n, clk) {}

      /* @brief construct instance for a system of given size.
       * @param name the symbolic name of this instance for reporting purposes
       * @param n the number of bits in this latch
       * @param clk the wire used as clock input
       */
      clockedlatch(const std::string& name, std::uint32_t n, const wire& clk) : clockedlatch(name, sim::vector(clk.system(), n), clk) {}

      /* @brief construct instance from a vector.
       * @param inputs the vector to use as input.
       */
      clockedlatch(const vector& inputs) : clockedlatch("", inputs) {}

      /* @brief construct instance for a system of given size.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to use as input.
       */
      clockedlatch(const std::string& name, const vector& inputs) : clockedlatch(name, inputs, inputs.system().undefined()) {}

      /* @brief construct instance for a system of given size.
       * @param inputs the vector to use as input.
       * @param clk the wire used as clock input
       */
      clockedlatch(const vector& inputs, const wire& clk) : clockedlatch("", inputs, clk) {}

      /* @brief construct instance for a system of given size.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to use as input.
       * @param clk the wire used as clock input
       */
      clockedlatch(const std::string& name, const vector& inputs, const wire& clk);

      /* @brief Assign a vector as inputs for this latch
       * @param rhs the vector to use as inputs
       */
      clockedlatch& operator =(const vector& rhs) { return setin(rhs); }

      /* @brief Assign a vector as inputs for this latch
       * @param rhs the vector to use as inputs
       */
      clockedlatch& setin(const vector& inputs);

      /* @return the vector used as input */
      vector in() const { return _getinputvector(1, getnoutputs()); }

      /* @brief assign a wire used as clock
       * @param enable the wire used as clock input
       */
      clockedlatch& setclk(const wire& clk);

      /* @return the wire used as enable input */
      wire clk() const { return _getinput(0); }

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

inline sim::clockedlatch::clockedlatch(const std::string& name, const vector& inputs, const wire& clk)
   : element(clk.system().state(), name, 1, inputs.size() + 1, inputs.size(), "clockedlatch", process(), generateC())
{
   getsystemstate()->verifySame(inputs.system().state());
   setclk(clk);
   setin(inputs);
}

inline sim::clockedlatch& sim::clockedlatch::setin(const vector& inputs)
{
   _setinputs(1, inputs);
   return *this;
}

inline sim::clockedlatch& sim::clockedlatch::setclk(const wire& clk)
{
   _setinput(0, clk);
   return *this;
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::clockedlatch::process()
{
   return [](systemstate* sys, elementstate* element)
      {
         if (sys->getwirestate(element->inputs[0]).isRising())
         {
            auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
            for (auto i = 0u; i < element->outputs.size(); i++)
            {
               auto state = sys->getwirestate(element->outputs[i]);
               auto nextstate = sys->getwirestate(element->inputs[1 + i]);
               if (state.logicstate() != nextstate.logicstate())
               {
                  sys->setwirestate(element->outputs[i], nextstate, nextstable);
               }
            }
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::clockedlatch::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
   };
}

inline sim::gencdata sim::clockedlatch::generateIRTree(const sim::elementstate* element)
{
   std::vector<codegen::StmtPtr> stmts;
   for (auto i = element->outputs.size(); i-- > 0;)
   {
      auto input = std::make_shared<codegen::GetExpr>(element->inputs[i + 1]);
      stmts.push_back(std::make_shared<codegen::SetStmt>(element->outputs[i], input));
   }
   auto blk = std::make_shared<codegen::Block>(stmts);
   return gencdata{(int)element->inputs[0], blk};
}

VECTOR_EXTENSIONS_IMPL(sim::clockedlatch)

#endif
