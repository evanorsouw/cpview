
#ifndef _LOR_H_
#define _LOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "element.h"
#include "gate.h"
#include "wallclock.h"

namespace sim
{
   class system;

   class lor : public gate
   {
   public:
      lor(const lor& rhs) = default;

      lor(const wire& c1, const wire& c2) : lor("", { c2, c1 }) {}
      lor(const std::string& name, const wire& c1, const wire& c2) : lor(name, { c2, c1 }) {}
      lor(const wire& c1, const wire& c2, const wire& c3) : lor("", { c3, c2, c1 }) {}
      lor(const std::string& name, const wire& c1, const wire& c2, const wire& c3) : lor(name, { c3, c2, c1 }) {}
      lor(const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lor("", { c4, c3, c2, c1 }) {}
      lor(const std::string& name, const wire& c1, const wire& c2, const wire& c3, const wire& c4) : lor(name, { c4, c3, c2, c1 }) {}
      lor(sim::system& sys, uint32_t ninputs) : lor(sys, "", ninputs) {}
      lor(sim::system& sys, const std::string& name, uint32_t ninputs) : lor(name, sim::vector(sys, ninputs)) {}
      lor(const std::initializer_list<wire>& inputs) : lor("", inputs) {}
      lor(const std::string& name, const std::initializer_list<wire>& inputs) : lor(name, sim::vector(inputs)) {}
      lor(const vector& inputs) : lor("", inputs) {}
      lor(const std::string& name, const vector& inputs);

   private:
      std::function<void(systemstate*, const elementstate*)> process();
   };
}

inline sim::lor::lor(const std::string& name, const vector& inputs)
   : gate(inputs.system(), name, 1, inputs.size(), 1, false, process())
{
   _setinputs(inputs);
}

inline std::function<void(sim::systemstate*, const sim::elementstate*)> sim::lor::process()
{
   return [](sim::systemstate* sys, const sim::elementstate* element)
      {
         auto newstate = sys->getwirestate(element->inputs[0]);
         for (auto i = 1u; i < element->inputs.size(); i++)
         {
            newstate = newstate.ored(sys->getwirestate(element->inputs[i]));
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
