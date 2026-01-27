
#ifndef _PART_H_
#define _PART_H_

#include <memory>
#include <string>

#include "elementstate.h" 
#include "system.h"
#include "systemstate.h"
#include "vector.h"
#include "wire.h"

namespace sim
{
   class elementstate;

   /* @brief a part is similar to a element but instead of reserving
    * inputs and allocating output, a part combines existing elements
    * into new functionality.
    */
   class part
   {
   private:
      std::shared_ptr<systemstate> _system;
      std::shared_ptr<elementstate> _element;

   protected:
      /**
       * @brief Create a custom part constructed from basic elements.
       * @param sys the system this part belongs to.
       * @param parttype the type of part e.g. '74181' if this part mimics a 74181 alu.
       * @param name the instance name of this part e.g. 'alulow'
       */
      part(const system& sys, const std::string& parttype, const std::string& name)
      {
         _system = sys.state();
         _element = std::make_shared<elementstate>();

         _element->process = [](systemstate* sys, elementstate* comp) {};
         _element->type = "part";
         _element->name = name;
         _element->parttype = parttype;
         _element->latency = 1;
         _system->registerelement(_element);
      }

      /* @brief convenience method, returns an always low wire */
      wire low() const { return system().low(); }

      /* @brief convenience method, returns an always high wire */
      wire high() const { return system().high(); }

      /* @brief convenience method, returns an always undefined wire */
      wire undefined() const { return system().undefined(); }

      void verifySameSystem(const wire& w) { return _system->verifySame(w.system().state()); }
      void verifySameSystem(const vector& v) { return _system->verifySame(v.system().state()); }

   public:
      virtual ~part() {}

      /* @returns the system associated with this part */
      sim::system system() const { return sim::system(_system); }

      /* @returns the arbitrary symbolic name for this part, e.g. '7400' or '6502' */
      const std::string& parttype() const { return _element->parttype; }

      /** @returns the arbitrary symbolic name for this instance, e.g. 'IC1', 'MUX23', 'ADDRMUX' */
      const std::string& name() const { return _element->name; }
   };
}

#endif
