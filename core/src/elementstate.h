
#ifndef _ELEMENTSTATE_H_
#define _ELEMENTSTATE_H_

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "elementdata.h"

namespace sim
{
   class systemstate;

   /* @brief class to capture the state of an element.
    * For most elements this state is enough to store all information.
    * Some elements may need to store more or different state. These
    * element can then use an additional elementdata instance.
    */
   class elementstate
   {
   public:
      ~elementstate() { delete data; }

   public:
      uint32_t id = -1;

      /* @brief captures the symbolic name of this instance. */
      std::string name;

      std::string parttype;

      /* @brief captures the latency of this element. Latency indicates how many
       * clock cycles are needed before changes on the input become visible at the
       * output.
       */
      uint32_t latency = 0;

      /* @brief contains the ids of the input wires for this element. */
      std::vector<uint32_t> inputs;

      /* @brief contains the ids of the output wires for this element. */
      std::vector<uint32_t> outputs;

      /* @brief the lambda that is called to do processing from inputs to outputs. */
      std::function<void(systemstate* sys, elementstate* elm)> process;

      /* @brief the lambda that is called to generate the C code for this element. */
      std::function<std::optional<int>(const elementstate*, std::string &)> generateC;

      /* @brief optional data */
      elementdata* data = 0;

      /* @brief the type of this element (e.g., "clock", "and", "mux") */
      std::string type;
   };

}

#endif
