
#ifndef _TFF_H_
#define _TFF_H_

#include <string>

#include "codegen.h"
#include "element.h"

namespace sim
{
   class system;

   /* @brief class that represents a T-flipflop.
    * https://en.wikipedia.org/wiki/Flip-flop_(electronics)
    */
   class tff : public element
   {
   public:
      /* @brief copy constructor */
      tff(const tff& rhs) = default;

      /* @brief construct instance for a system
       * @param sys the system this device is part of
       */
      explicit tff(const sim::system& sys) : tff(sys, "") {}

      /* @brief construct an instance for a clock system with a name
       * @param sys the system this device is part of
       * @param name the symbolic name of this instance for reporting purposes
       */
      tff(const sim::system& sys, const std::string& name) : tff(name, sys.undefined(), sys.undefined()) {}

      /* @brief construct a instance from a clock input
       * @param clk the wire to use a clock signal
       */
      explicit tff(const wire& clk) : tff("", clk, clk.system().undefined()) {}

      /* @brief construct an instance from a clock input
       * @param clk the wire to use a clock signal
       * @param t the wire representing the T signal
       */
      tff(const wire& clk, const wire& t) : tff("", clk, t) {}

      /* @brief construct a named instance from a clock input
       * @param name the symbolic name of this instance for reporting purposes
       * @param clk the wire to use a clock signal
       * @param t the wire representing the T signal
       */
      tff(const std::string& name, const wire& clk, const wire& t);

      /* @brief set the wire that is used as clock
       * @param clk the wire to use a clock signal
       */
      tff& clk(const wire& clk) { _setinput(0, clk); return *this; }

      /* @return the wire used as clock signal */
      wire clk() { return _getinput(0); }

      /* @brief set the wire that is used as T input
       * @param t the wire to use a T signal
       */
      tff& t(const wire& t) { _setinput(1, t); return *this; }

      /* @return the wire used as T input */
      wire t() { return _getinput(1); }

      /* @return the wire used as output */
      wire q() const { return _getoutput(0); }

      /* @return the wire used as inverted output */
      wire nq() const { return _getoutput(1); }

      operator wire() const { return q(); }

      WIRE_EXTENSIONS_DECL()

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
      static sim::gencdata generateIRTree(const sim::elementstate* element);
   };
}

inline sim::tff::tff(const std::string& name, const wire& clk, const wire& t)
   : element(clk.system().state(), name, 1, 2, 2, "tff", process(), generateC())
{
   _setinputs({ t, clk });
   setwirestate(_getoutput(0), wirestate::low());
   setwirestate(_getoutput(1), wirestate::high());
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::tff::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto state = sys->getwirestate(element->outputs[0]);
         auto clk = sys->getwirestate(element->inputs[0]);
         if (clk.isRising())
         {
            auto t = sys->getwirestate(element->inputs[1]);
            auto nextstate = state;
            if (t.isLogicHigh())
            {
               nextstate = state.inverted();
            }
            else if (!t.isLogicLow())
            {
               nextstate = wirestate::undefined();
            }
            if (state.logicstate() != nextstate.logicstate())
            {
               auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
               sys->setwirestate(element->outputs[0], nextstate, nextstable);
               sys->setwirestate(element->outputs[1], nextstate.inverted(), nextstable);
            }
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::tff::generateC() const
{
   return [&](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
      };
}

inline sim::gencdata sim::tff::generateIRTree(const sim::elementstate* element)
{
   codegen::ExprPtr q = std::make_shared<codegen::GetExpr>(element->outputs[1]);
   auto setq = std::make_shared<codegen::SetStmt>(element->outputs[0], q);

   codegen::ExprPtr nq = std::make_shared<codegen::NotExpr>(q);
   auto setnq = std::make_shared<codegen::SetStmt>(element->outputs[1], nq);

   auto thenBlock = std::make_shared<codegen::Block>(std::vector<codegen::StmtPtr>({setq, setnq}));

   auto t = std::make_shared<codegen::GetExpr>(element->inputs[1]);
   auto ift = std::make_shared<codegen::IfStmt>(t, thenBlock);
   return gencdata{ (int)element->inputs[0], ift };
}

WIRE_EXTENSIONS_IMPL(sim::tff)

#endif
