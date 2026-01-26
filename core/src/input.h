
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

   protected:
      std::function<void(systemstate*, const elementstate*)> process();
   };
}

inline sim::input::input(const sim::system& sys, const std::string& name, wirestate initialvalue)
   : element(sys.state(), name, 0, 0, 1, "input", process(), generateC())
{
   *this = initialvalue;
}

inline sim::input& sim::input::operator=(wirestate rhs)
{
   setwirestate(q(), rhs);
   return *this;
}


inline std::function<void(sim::systemstate*, const sim::elementstate*)> sim::input::process()
{
   return[](systemstate* sys, const elementstate* element) {};
}

#endif
