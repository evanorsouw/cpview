
#ifndef _INPUT_H_
#define _INPUT_H_

#include <iostream>
#include <memory>
#include <string>

#include "element.h"
#include "elementstate.h"
#include "systemstate.h"

namespace sim
{
   class system;

   /* @brief class that provides a hook to pass an externally provided value into the system */
   class input : public element
   {
   public:
      struct inputdata : public elementdata {
         bool initialstate;
      };
   public:
      input(const input& rhs) = default;

      /* @brief construct an instance with an undefined value
       * @param sys the system this input belong to.
       */
      input(const sim::system& sys) : input(sys, "") {}

      /* @brief construct an instance with a name and an undefined value
       * @param sys the system this input belong to.
       * @param name the symbolic name of this instance for diagnostic purposes
       */
      input(const sim::system& sys, const std::string& name) : input(sys, name, wirestate::undefined()) {}

      /* @brief construct an instance with an initial value
       * @param sys the system this input belong to.
       * @param initialvalue the state the input should take
       */
      input(const sim::system& sys, wirestate initialvalue) : input(sys, "", initialvalue) {}

      /* @brief construct an instance with an initial value
       * @param sys the system this input belong to.
       * @param initialvalue the state the input should take
       */
      input(const sim::system& sys, bool initialvalue) : input(sys, "", wirestate(initialvalue)) {}

      /* @brief construct an instance with a name and an initial value
       * @param sys the system this input belong to.
       * @param initialvalue the state the input should take
       */
      input(const sim::system& sys, const std::string& name, bool initialvalue) : input(sys, name, wirestate(initialvalue)) {}

      /* @brief construct an instance with a name and an initial value
       * @param sys the system this input belong to.
       * @param initialvalue the state the input should take
       */
      input(const sim::system& sys, const std::string& name, wirestate initialvalue);

      /* @brief assign a new state to the input
       * @param value the new state of the input
       */
      input& operator=(wirestate value);

      /* @brief assign a new state to the input
       * @param rhs the new state of the input
       */
      input& operator=(bool value) { return *this = wirestate(value); }

      /* @returns the output wire of this gate */
      wire q() const { return _getoutput(0); }

      /* @returns the output wire of this gate */
      operator wire() const { return q(); }

      /* @brief register this input for import in generated C code
       * @param name the name to use for the generated ds_set_<name>(int) function
       * @returns this for chaining
       */
      input& importas(const std::string& name);

   protected:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

inline sim::input::input(const sim::system& sys, const std::string& name, wirestate initialvalue)
   : element(sys.state(), name, 0, 0, 1, "input", process(), generateC())
{
   auto data = new inputdata();
   data->initialstate = initialvalue;
   setelementdata(data);
   *this = initialvalue;
}

inline sim::input& sim::input::operator=(wirestate rhs)
{
   setwirestate(q(), rhs);
   return *this;
}

inline sim::input& sim::input::importas(const std::string& name)
{
   getsystemstate()->importwire(name, q().id());
   return *this;
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::input::process()
{
   return[](systemstate* sys, elementstate* element) {};
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::input::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::TypeCode:
      case genclass::Vars:
      case genclass::Code:
         break;
      case genclass::InitCode:
         return gencdata{ 0,
            "set(wiresnow," + std::to_string(element->outputs[0]) + "," +
               std::to_string(((inputdata*)(element->data))->initialstate) + ");" };
      }
      return gencdata{};
      };
}

#endif
