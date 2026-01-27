
#ifndef _JKFF_H_
#define _JKFF_H_

#include <memory>
#include <string>

#include "element.h"

namespace sim
{
   class system;

   /* @brief class that represents a JK-flipflop.
    * https://en.wikipedia.org/wiki/Flip-flop_(electronics)
    */
   class jkff : public element
   {
   public:
      /* @brief copy constructor */
      jkff(const jkff& rhs) = default;

      /* @brief construct instance for a system
       * @param sys the system this device is part of
       */
      jkff(sim::system& sys) : jkff(sys, "") {}

      /* @brief construct an instance for a clock system with a name
       * @param sys the system this device is part of
       * @param name the symbolic name of this instance for reporting purposes
       */
      jkff(sim::system sys, const std::string& name) : jkff("", sys.undefined(), sys.undefined(), sys.undefined()) {}

      /* @brief construct an instance from a clock input
       * @param clk the wire to use a clock signal
       */
      jkff(const wire& clk) : jkff("", clk) {}

      /* @brief construct a named instance from a clock input
       * @param name the symbolic name of this instance for reporting purposes
       * @param clk the wire to use a clock signal
       */
      jkff(const std::string& name, const wire& clk) : jkff(name, clk, clk.system().undefined(), clk.system().undefined()) {}

      /* @brief construct a named instance from a clock input
       * @param clk the wire to use a clock signal
       * @param j the wire representing the J signal
       * @param k the wire representing the K signal
       */
      jkff(const wire& clk, const wire& j, const wire& k) : jkff("", clk, j, k) {}

      /* @brief construct a named instance from a clock input
       * @param name the symbolic name of this instance for reporting purposes
       * @param clk the wire to use a clock signal
       * @param j the wire representing the J signal
       * @param k the wire representing the K signal
       */
      jkff(const std::string& name, const wire& clk, const wire& j, const wire& k);

      /* @brief set the wire that is used as clock
       * @param clk the wire to use a clock signal
       */
      jkff& setclk(const wire& clk) { _setinput(0, clk); return *this; }

      /* @return the wire used as clock signal */
      wire clk() { return _getinput(0); }

      /* @brief set the wire that is used as J input
       * @param j the wire to use a J signal
       */
      jkff& setj(const wire& j) { _setinput(1, j); return *this; }

      /* @return the wire used as J signal */
      wire j() { return _getinput(1); }

      /* @brief set the wire that is used as K input
       * @param k the wire to use a K signal
       */
      jkff& setk(const wire& k) { _setinput(2, k); return *this; }

      /* @return the wire used as K signal */
      wire k() { return _getinput(2); }

      /* @return the wire used as output */
      wire q() const { return _getoutput(0); }

      /* @return the wire used as inverted output */
      wire nq() const { return _getoutput(1); }

      /* the cast-way to get the non inverted output of this flipflop */
      operator wire() const { return q(); }

      WIRE_EXTENSIONS_DECL()

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

inline sim::jkff::jkff(const std::string& name, const wire& clk, const wire& j, const wire& k)
   : element(clk.system().state(), name, 1, 3, 2, "jkff", process(), generateC())
{
   _setinputs({ k,j,clk });
   // because of the internal feedback when j=k=1, we cannot set the outputs to undefined.
   // otherwise the ff will never come out of the undefined state
   setwirestate(_getoutput(0), wirestate::low());
   setwirestate(_getoutput(1), wirestate::high());
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::jkff::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto state = sys->getwirestate(element->outputs[0]);
         auto clk = sys->getwirestate(element->inputs[0]);
         if (clk.isRising())
         {
            auto j = sys->getwirestate(element->inputs[1]);
            auto k = sys->getwirestate(element->inputs[2]);
            wirestate nextstate = wirestate::undefined();
            if (j.isLogicHigh())
            {
               if (k.isLogicHigh())
                  nextstate = state.inverted();
               else if (k.isLogicLow())
                  nextstate = wirestate::high();
            }
            else if (j.isLogicLow())
            {
               if (k.isLogicHigh())
                  nextstate = wirestate::low();
               else if (k.isLogicLow())
                  nextstate = state;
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

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::jkff::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      auto j = std::to_string(element->inputs[1]);
      auto k = std::to_string(element->inputs[2]);
      auto q = std::to_string(element->outputs[0]);
      auto nq = std::to_string(element->outputs[1]);
      switch (gen)
      {
      case genclass::TypeCode:
      case genclass::Vars:
      case genclass::InitCode:
         return gencdata{};
      case genclass::Code:
         return gencdata{ (int)element->inputs[0],
            "if (get(" + j + ")&get(" + k + "))\n{\n"
            "  set(" + q + ",1-get(" + q + "));\n"
            "  set(" + nq + ",get(" + q + "));\n"
            "}\nelse if (get(" + j + ")&(1-get(" + k + ")))\n{\n"
            "  set(" + q + ",1);\n"
            "  set(" + nq + ",0);\n"
            "}\nelse if ((1-get(" + j + "))&get(" + k + "))\n{\n"
            "  set(" + q + ",0);\n"
            "  set(" + nq + ",1);\n"
            "}\n" };
         }
      return gencdata{};
   };
}

WIRE_EXTENSIONS_IMPL(sim::jkff)

#endif
