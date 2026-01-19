
#ifndef _LAND_H_
#define _LAND_H_

#include <memory>
#include <string>

#include "gate.h"

namespace sim
{
   class system;

   /* @brief logical AND operation on a vector or 2 or more wires. */
   class land : public gate
   {
   public:
      land(const land& rhs) = default;

      /* @brief construct an AND on 2 wires
       * @param c1 wire1
       * @param c2 wire2
       */
      land(const wire& c1, const wire& c2);

      /* @brief construct an AND on 2 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       */
      land(const std::string& name, const wire& c1, const wire& c2);

      /* @brief construct an AND on 3 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      land(const wire& c1, const wire& c2, const wire& c3);

      /* @brief construct an AND on 3 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       */
      land(const std::string& name, const wire& c1, const wire& c2, const wire& c3);

      /* @brief construct an AND on 4 wires
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      land(const wire& c1, const wire& c2, const wire& c3, const wire& c4);

      /* @brief construct an AND on 4 wires with a name
       * @param name the symbolic name of this instance for reporting purposes
       * @param c1 wire1
       * @param c2 wire2
       * @param c3 wire3
       * @param c4 wire4
       */
      land(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4);

      /* @brief construct an unconnected AND gate with N inputs.
       * @param sys the clock system to work in
       * @param ninputs the number of inputs for this and gate
       */
      land(sim::system& sys, uint32_t ninputs);

      /* @brief construct an unconnected AND gate with N inputs with a name.
       * @param sys the clock system to work in
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this and gate
       */
      land(sim::system& sys, const std::string& name, uint32_t ninputs);

      /* @brief construct an AND gate for a list of wires.
       * @param inputs the wires to and
       */
      land(const std::initializer_list<wire>& inputs);

      /* @brief construct an AND gate from a list of wires with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param ninputs the number of inputs for this and gate
       */
      land(const std::string& name, const std::initializer_list<wire>& inputs);

      /* @brief construct an AND gate for a vector.
       * @param inputs the vector to AND
       */
      land(const vector& inputs);

      /* @brief construct an AND gate for a vector with a name.
       * @param name the symbolic name of this instance for reporting purposes
       * @param inputs the vector to AND
       */
      land(const std::string& name, const vector& inputs);

   private:
      std::function<void(systemstate*, const elementstate*)> process();
   };
}

inline sim::land::land(const wire& c1, const wire& c2)
   : land("", { c2, c1 })
{
}

inline sim::land::land(const std::string& name, const wire& c1, const wire& c2)
   : land(name, { c2, c1 })
{
}

inline sim::land::land(const wire& c1, const wire& c2, const wire& c3)
   : land("", { c3, c2, c1 })
{
}

inline sim::land::land(const std::string& name, const wire& c1, const wire& c2, const wire& c3)
   : land(name, { c3, c2, c1 })
{
}

inline sim::land::land(const wire& c1, const wire& c2, const wire& c3, const wire& c4)
   : land("", { c4, c3, c2, c1 })
{
}

inline sim::land::land(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4)
   : land(name, { c4, c3, c2, c1 })
{
}

inline sim::land::land(sim::system& sys, uint32_t ninputs)
   : land(sys, "", ninputs)
{
}

inline sim::land::land(sim::system& sys, const std::string& name, uint32_t ninputs)
   : land(name, sim::vector(sys, ninputs))
{
}

inline sim::land::land(const std::initializer_list<wire>& inputs)
   : land("", inputs)
{
}

inline sim::land::land(const std::string& name, const std::initializer_list<wire>& inputs)
   : land(name, sim::vector(inputs))
{
}

inline sim::land::land(const vector& inputs)
   : land("", inputs)
{
}

inline sim::land::land(const std::string& name, const vector& inputs)
   : gate(inputs.system(), name, 1, inputs.size(), 1, false, process())
{
   _setinputs(inputs);
}

inline std::function<void(sim::systemstate*, const sim::elementstate*)> sim::land::process()
{
   return [](sim::systemstate* sys, const sim::elementstate* element)
      {
         auto newstate = sys->getwirestate(element->inputs[0]);
         for (auto i = 1u; i < element->inputs.size(); i++)
         {
            newstate = newstate.anded(sys->getwirestate(element->inputs[i]));
         }
         auto state = sys->getwirestate(element->outputs[0]);
         if (state.transitionCleared() != newstate.transitionCleared())
         {
            auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
            sys->setwirestate(element->outputs[0], newstate, nextstable);
         }
      };
}

#endif
