
#ifndef _BUS_H_
#define _BUS_H_

#include "element.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim
{
   /* @brief class that allows multiple wires to be connected directly without logic.
    * A bus has N bits and the bus-state of each bit is typically determined by 2 or
    * more wires. For each individual bit, the wires should not have conflicting
    * active states. This would lead to shorted-state. Similarly if none of the
    * input wires for a bit are enabled, the bus state for this bit will be open.
    * Wires connected to a bus typically need a driver in between to selectively
    * enable only 1 of them.
    */
   class bus : public element
   {
   public:
      bus(const bus& rhs) = default;

      /* @brief construct a bus instance for N bits.
       * @param sys the clock system to use
       * @param width the number of bits on this bus.
       */
      bus(const sim::system& sys, uint32_t width) : bus(sys, "", width) {}

      /* @brief construct a bus instance for N bits with a name.
       * @param sys the clock system to use
       * @param name the symbolic name of this instance for reporting purposes.
       * @param width the number of bits on this bus.
       */
      bus(const sim::system& sys, const std::string& name, uint32_t width) : element(sys.state(), name, 0, 0, width, "bus", process(), generateC()) {}

      /* @brief connect a vector to this bus.
       * @param source the vector to connect
       * @returns this
       */
      bus& connect(const vector& source);

      /* @brief cast-way of getting to the output */
      vector q() const { return _getoutputvector(0, getnoutputs()); }

      /* @brief cast-way of getting to the output */
      operator vector() const { return q(); }

      /* @returns the number of wires on this bus */
      std::uint32_t size() const { return getnoutputs(); }

      /* @param idx 0-based index of the wire of this bus to retrieve
       * @returns the wire representing the combined state of the nth bit
       */
      wire operator[](uint32_t idx) const;

      VECTOR_EXTENSIONS_DECL()

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

inline sim::bus& sim::bus::connect(const vector& source)
{
   if (source.size() != getnoutputs())
      throw std::invalid_argument("vector width='" + std::to_string(source.size()) + "' does not match bus width='" + std::to_string(getnoutputs()) + "'");

   _addinputs(source);
   return *this;
}

inline sim::wire sim::bus::operator[](uint32_t idx) const
{
   if (idx >= getnoutputs())
      throw std::invalid_argument("bus index out of range");
   return _getoutput(idx);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::bus::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         if (element->inputs.size() == 0)
            return;

         auto newstable = sys->now() + element->latency + rand() % sys->fluctuation();
         for (auto i = 0u; i < element->outputs.size(); ++i)
         {
            auto nextstate = sys->getwirestate(element->inputs[i]);
            for (auto j = i + element->outputs.size(); j < element->inputs.size(); j += element->outputs.size())
            {
               nextstate = nextstate.combine(sys->getwirestate(element->inputs[j]));
            }
            sys->setwirestate(element->outputs[i], nextstate, newstable);
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::bus::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::Vars:
      case genclass::TypeCode:
      case genclass::InitCode:
         return gencdata{};
      case genclass::Code:
         {
            auto width = element->outputs.size();
            std::string source;
            for (size_t i = 0; i < width; ++i)
            {
               source += "set(" + std::to_string(element->outputs[i]) + ", ";
               bool first = true;
               for (auto j = i; j < element->inputs.size(); j += width)
               {
                  if (!first) source += "|";
                  source += "get(" + std::to_string(element->inputs[j]) + ")";
                  first = false;
               }
               source += ");\n";
            }
            return gencdata{0, source};
         }
      }
      return gencdata{};
   };
}

VECTOR_EXTENSIONS_IMPL(sim::bus)

#endif
