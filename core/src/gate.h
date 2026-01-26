
#ifndef _GATE_H_
#define _GATE_H_

#include "element.h"
#include "system.h"
#include "extensions.h"

namespace sim
{
   /* @brief baseclass for gate elements, i.e. elements with multiple inputs and 1 output.
    * This one output is exposed as q().
    */
   class gate : public element
   {
   protected:
      gate(sim::system sys,
         const std::string& name,
         uint32_t latency,
         uint32_t ninputs, uint32_t noutputs, const std::string& type,
         std::function<void(systemstate*, const elementstate*)> process,
         std::function<std::optional<int>(const elementstate*,std::string &)> generateC);

   public:

      /* @brief get the wire connected to an inpout of this gtate
       * @param idx index of input
       * @returns the input wire
       */
      wire getinput(uint32_t idx) const { return this->_getinput(idx); }

      /* @returns the output of this element */
      wire q() const { return _getoutput(0); }

      /* cast-way to get the output wire */
      operator wire() const { return q(); }

      WIRE_EXTENSIONS_DECL()
   };
}

inline sim::gate::gate(sim::system sys, const std::string& name, uint32_t latency,
   uint32_t ninputs, uint32_t noutputs, const std::string& type,
   std::function<void(systemstate*, const elementstate*)> process,
   std::function<std::optional<int>(const elementstate*, std::string &)> generateC)
   : element(sys.state(), name, latency, ninputs, noutputs, type, process, generateC)
{
}

WIRE_EXTENSIONS_IMPL(sim::gate)

#endif
