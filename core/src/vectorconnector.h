
#ifndef _VECTORCONNECTOR_H_
#define _VECTORCONNECTOR_H_

#include "element.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim
{
   /* @brief class that allows a vector to be connected to another
    * vector that may not exist yet. When the input becomes connected
    * the already attached wires will immediately take the state of the input.
    * A connector is in essence a bus with 0 or 1 input.
    */
   class vectorconnector : public element
   {
   public:
      vectorconnector(const vectorconnector& rhs) = default;

      /* @brief construct a connector instance for N bits.
       * @param sys the clock system to use
       * @param width the number of bits on this connector.
       */
      vectorconnector(const sim::system& sys, uint32_t width) : vectorconnector(sys, "", width) {}

      /* @brief construct a connector instance from a source.
       * @param v the vector to be used as input
       */
      vectorconnector(const sim::vector& v) : vectorconnector(v.system(), "", v.size()) { connect(v); }

      /* @brief construct a connector instance for N bits with a name.
       * @param sys the clock system to use
       * @param name the symbolic name of this instance for reporting purposes.
       * @param width the number of bits on this connector.
       */
      vectorconnector(const sim::system& sys, const std::string& name, uint32_t width)
         : element(sys.state(), name, 0, width, width, "vectorconnector", process(), generateC()) {
      }

      /* @brief connect a source vector to this connector. Any previous source
       * is disconnected.
       * @param source the vector to connect
       * @returns this
       */
      vectorconnector& connect(const vector& source);

      /* @return the vector used as input */
      vector in() const { return _getinputvector(0, getnoutputs()); }

      /* @brief convenience method to connect a vector as source */
      vectorconnector& operator=(const vector& source) { connect(source); return *this; }

      /* @returns the output vector of this connector */
      vector q() const { return _getoutputvector(0, getnoutputs()); }

      /* @brief cast-way of getting to the output */
      operator vector() const { return q(); }

      /* @brief the number of this in this connector */
      uint32_t size() const { return getnoutputs(); }

      /* @param idx 0-based index of the wire of this bus to retrieve
       * @returns the wire representing the combined state of the nth bit
       */
      wire operator[](uint32_t idx) const;

      VECTOR_EXTENSIONS_DECL();

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

inline sim::vectorconnector& sim::vectorconnector::connect(const vector& source)
{
   if (source.size() != getnoutputs())
      throw std::invalid_argument("source does not match connector size");
   _setinputs(0, source);
   return *this;
}

inline sim::wire sim::vectorconnector::operator[](uint32_t idx) const
{
   if (idx >= getnoutputs())
      throw std::invalid_argument("bus index out of range");
   return _getoutput(idx);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::vectorconnector::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto newstable = sys->now() + element->latency + rand() % sys->fluctuation();
         for (auto i = 0u; i < element->outputs.size(); ++i)
         {
            sys->setwirestate(element->outputs[i], sys->getwirestate(element->inputs[i]), newstable);
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::vectorconnector::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::InitCode:
      case genclass::TypeCode:
         return gencdata{};
      case genclass::Code:
         {
            std::string source;
            for (auto i = 0u; i < element->outputs.size(); ++i)
            {
               source += "set(" + std::to_string(element->outputs[i]) + ",get(" + std::to_string(element->inputs[i]) + "));\n";
            }
            return gencdata{0, source};
         }
      }
      return gencdata{};
   };
}

VECTOR_EXTENSIONS_IMPL(sim::vectorconnector);

#endif

