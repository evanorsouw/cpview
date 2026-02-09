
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
       * @param clock the clock to use for disabling the reset
       * @param delay the amount of clocks after which the reset is de-asserted
       */
      reset(const sim::wire& clock, uint32_t delay) : reset("", clock, delay) {}

      /* @brief create an instance with a name that is low for an amount of clocks
       * @param clock the clock to use for disabling the reset
       * @param symbolic name for diagnostic purposes.
       * @param delay the amount of clocks after which the reset is de-asserted
       */
      reset(const std::string& name, const sim::wire& clock, uint32_t delay);

      /* @returns the output state of the reset signal (low = active reset) */
      wire q() const { return _getoutput(0); }

      /* @returns the output state of the reset signal (low = active reset) */
      operator wire() const { return q(); }

      WIRE_EXTENSIONS_DECL()

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<irdata(const sim::elementstate*)> generateC() const;
   };
}

inline sim::reset::reset(const std::string& name, const sim::wire& clock, uint32_t delay)
   : element(clock.system().state(), name, 0, 1, 1, "reset", process(), generateC())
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

inline std::function<sim::irdata(const sim::elementstate*)> sim::reset::generateC() const
{
   return [](const sim::elementstate* element)
      {
         auto data = static_cast<const reset::resetdata*>(element->data);
         auto countername = "countdown" + std::to_string(element->id);
         auto initnode = std::make_shared<codegen::rawnode>(
            "static int " + countername + " = " + std::to_string(data->delay) + ";\n"
            "if (" + countername + " > 0)\n   " + countername + "--;\n");
         auto valuenode = std::make_shared<codegen::rawnode>(countername + "==0");
         auto setnode = std::make_shared<codegen::setnode>(element->outputs[0], valuenode);
         auto codenode = std::make_shared<codegen::blocknode>(std::vector<codegen::pnode>({ initnode, setnode }));
         return irdata()
            .clk((int)element->inputs[0])
            .withcode(codenode);
      };
}

WIRE_EXTENSIONS_IMPL(sim::reset)

#endif

