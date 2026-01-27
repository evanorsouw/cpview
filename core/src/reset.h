
#ifndef _RESET_H_
#define _RESET_H_

#include "clock.h"
#include "element.h"

namespace sim
{
   /* @brief class that implements an active-low reset that holds for a configurable
    * amount of time .
    */
   class reset : public element
   {
   public:
      struct resetdata : public elementdata {
         uint32_t delay = 0;
         uint32_t count = 0;
      };
   public:
      reset(const reset& rhs) = default;

      /* @brief create an instance that is low for an amount of clocks
       * @param sys the system this clock belong to
       * @param delay the amount of clocks after which the reset is de-asserted
       */
      reset(sim::system& sys, const sim::wire &clock, uint32_t delay) : reset(sys, "", clock, delay) {}

      /* @brief create an instance with a name that is low for an amount of clocks
       * @param sys the system this clock belong to
       * @param synbolic name for diagnostic purposes.
       * @param delay the amount of clocks after which the reset is de-asserted
       */
      reset(sim::system& sys, const std::string& name, const sim::wire &clock, uint32_t delay);

      /* @returns the output state of the reset signal (low = active reset) */
      wire q() const { return _getoutput(0); }

      /* @returns the output state of the reset signal (low = active reset) */
      operator wire() const { return q(); }

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

inline sim::reset::reset(sim::system& sys, const std::string& name, const sim::wire& clock, uint32_t delay)
   : element(sys.state(), name, 0, 1, 1, "reset", process(), generateC())
{
   auto data = new resetdata();
   data->delay = delay;
   setelementdata(data);
   _setinput(0, clock);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::reset::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto clk = sys->getwirestate(element->inputs[0]);
         auto state = sys->getwirestate(element->outputs[0]);
         auto data = static_cast<reset::resetdata*>(element->data);
         if (clk.isRising())
         {
            if (data->count < data->delay)
            {
               data->count++;
            }
         }
         auto nextstate = data->count < data->delay ? wirestate::low() : wirestate::high();
         if (state.logicstate() != nextstate.logicstate())
         {
            sys->setwirestate(element->outputs[0], nextstate, sys->now());
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::reset::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::InitCode:
      case genclass::TypeCode:
         return gencdata{};
      case genclass::Code:
         {
            auto data = static_cast<const reset::resetdata*>(element->data);
            auto countername = "countdown" + std::to_string(element->id);
            std::string source =
               "static int " + countername + " = " + std::to_string(data->delay) + ";\n"
               "if (isrising(" + std::to_string(element->inputs[0]) + "))\n{\n"
               "   if (" + countername + " > 0)\n      " + countername + "--;\n"
               "   set(" + std::to_string(element->outputs[0]) + ", "+countername+" == 0);\n"
               "}\n";
            return gencdata{(int)element->inputs[0], source};
         }
      }
      return gencdata{};
   };
}

#endif

