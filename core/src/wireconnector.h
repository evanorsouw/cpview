
#ifndef _WIRECONNECTOR_H_
#define _WIRECONNECTOR_H_

#include "codegen.h"
#include "gate.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim
{
   /* @brief class that allows a wire to be connected to another
    * wire that may not exist yet. When the input becomes connected
    * the already attached wires will immediately take the state of
    * the input.
    * A wireconnector is in essence a 1-bit bus with 0 or 1 input.
    */
   class wireconnector : public gate
   {
   public:
      wireconnector(const wireconnector& rhs) = default;

      /* @brief construct a wireconnector instance for N bits.
       * @param sys the clock system to use
       * @param width the number of bits on this connector.
       */
      wireconnector(const sim::system& sys) : wireconnector(sys, "") {}

      /* @brief construct a wireconnector instance for N bits with a name.
       * @param sys the clock system to use
       * @param name the symbolic name of this instance for reporting purposes.
       * @param width the number of bits on this connector.
       */
      wireconnector(const sim::system& sys, const std::string& name) : gate(sys.state(), name, 0, 1, 1, "wireconnector", process(), generateC()) {}

      /* @brief construct a connector instance from a source.
       * @param w the number wire to be used as input
       */
      wireconnector(const sim::wire& wire) : wireconnector(wire.system(), "") { connect(wire); }

      /* @brief connect a source wire to this connector. Any previous source
       * is disconnected.
       * @param source the wire to connect
       * @returns this
       */
      wireconnector& connect(const wire& w) { _setinput(0, w); return *this; }

      /* @return the wire used as input */
      wire in() const { return _getinput(0); }

      /* @brief convenience method to connect a wire as source */
      wireconnector& operator=(const wire& w) { connect(w); return *this; }

   private:
      std::function<void(sim::systemstate*, sim::elementstate*)> process();
      std::function<gencdata(genclass, const elementstate*)> generateC();
      static sim::gencdata generateIRTree(const sim::elementstate*);
   };
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::wireconnector::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto newstable = sys->now() + element->latency + rand() % sys->fluctuation();
         sys->setwirestate(element->outputs[0], sys->getwirestate(element->inputs[0]), newstable);
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::wireconnector::generateC()
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
      };
}

inline sim::gencdata sim::wireconnector::generateIRTree(const sim::elementstate* element)
{
   auto input = std::make_shared<codegen::GetExpr>(element->inputs[0]);
   auto stmt = std::make_shared<codegen::SetStmt>(element->outputs[0], input);
   return gencdata{0, stmt};
}

#endif

