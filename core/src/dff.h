
#ifndef _DFF_H_
#define _DFF_H_

#include <memory>
#include <string>

#include "codegen.h"
#include "element.h"

namespace sim
{
   class system;

   /* @brief class that represents a D-flipflop.
    * https://en.wikipedia.org/wiki/Flip-flop_(electronics)
    */
   class dff : public element
   {
   public:
      /* @brief copy constructor */
      dff(const dff& rhs) = default;

      /* @brief construct instance for a system
       * @param sys the system this device is part of
       */
      dff(const sim::system& sys) : dff(sys, "") {}

      /* @brief construct an instance for a clock system with a name
       * @param sys the system this device is part of
       * @param name the symbolic name of this instance for reporting purposes
       */
      dff(const sim::system sys, const std::string name) : dff(name, sys.undefined(), sys.undefined()) {}

      /* @brief construct an instance from a clock input
       * @param clk the wire to use a clock signal
       */
      dff(const wire& clk) : dff("", clk) {}

      /* @brief construct a named instance from a clock input
       * @param name the symbolic name of this instance for reporting purposes
       * @param clk the wire to use a clock signal
       */
      dff(const std::string& name, const wire& clk) : dff(name, clk, clk.system().undefined()) {}

      /* @brief construct a named instance from a clock input
       * @param clk the wire to use a clock signal
       * @param d the wire representing the D signal
       */
      dff(const wire& clk, const wire& d) : dff("", clk, d) {}

      /* @brief construct a named instance from a clock input
       * @param name the symbolic name of this instance for reporting purposes
       * @param clk the wire to use a clock signal
       * @param d the wire representing the D signal
       */
      dff(const std::string& name, const wire& clk, const wire& d);

      /* @brief set the wire that is used as clock
       * @param clk the wire to use a clock signal
       */
      dff& clk(const wire& clk) { _setinput(0, clk); return *this; }

      /* @return the wire used as clock signal */
      wire clk() { return _getinput(0); }

      /* @brief set the wire that is used as T input
       * @param t the wire to use a T signal
       */
      dff& setd(const wire& d) { _setinput(1, d); return *this; }

      /* @return the wire used as T input */
      wire d() { return _getinput(1); }

      /* @return the wire used as output */
      wire q() const { return _getoutput(0); }

      /* @return the wire used as inverted output */
      wire nq() const { return _getoutput(1); }

      /* @brief cast-way to get non inverted the output */
      operator wire() const { return q(); }

      WIRE_EXTENSIONS_DECL()

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
      static sim::gencdata generateIRTree(const sim::elementstate* element);
   };
}

inline sim::dff::dff(const std::string& name, const wire& clk, const wire& d)
   : element(clk.system().state(), name, 1, 2, 2, "dff", process(), generateC())
{
   _setinputs({ d,clk });
   // because of the typical scenario to use the dff as toggle via d(nq(), we cannot leave the outputs undefined.
   // otherwise the ff will never come out of the undefined state
   setwirestate(_getoutput(0), wirestate::low());
   setwirestate(_getoutput(1), wirestate::high());
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::dff::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto state = sys->getwirestate(element->outputs[0]);
         auto clk = sys->getwirestate(element->inputs[0]);
         if (clk.isRising())
         {
            auto d = sys->getwirestate(element->inputs[1]);
            if (state.logicstate() != d.logicstate())
            {
               auto nextstable = sys->now() + element->latency + (rand() % sys->fluctuation());
               sys->setwirestate(element->outputs[0], d, nextstable);
               sys->setwirestate(element->outputs[1], d.inverted(), nextstable);
            }
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::dff::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
   };
}

inline sim::gencdata sim::dff::generateIRTree(const sim::elementstate* element)
{
   codegen::ExprPtr d = std::make_shared<codegen::GetExpr>(element->inputs[1]);
   auto setq = std::make_shared<codegen::SetStmt>(element->outputs[0], d);

   codegen::ExprPtr notd = std::make_shared<codegen::NotExpr>(d);
   auto setnq = std::make_shared<codegen::SetStmt>(element->outputs[1], notd);

   auto blk = std::make_shared<codegen::Block>(std::vector<codegen::StmtPtr>({setq, setnq}));
   return gencdata{(int)element->inputs[0], blk};
}

WIRE_EXTENSIONS_IMPL(sim::dff)

#endif
