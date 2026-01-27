
#ifndef _ELEMENT_H_
#define _ELEMENT_H_

#include <algorithm>
#include <concepts>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "elementdata.h"
#include "elementstate.h"
#include "gencdata.h"

namespace sim
{
   class vector;
   class system;
   class systemstate;
   class wire;
   class wirestate;

   /* @brief base-class for any element. Defines the inputs and output
    * of the elements and its latency. The element will create entries
    * to connect input wires and create output wires for outputs.
    * Latency determine the number of clock ticks that signals take to
    * propagate from input to output.
    * Some general additional information is also stored here as well custom
    * data needed for some elements.
    */
   class element
   {
   private:
      std::shared_ptr<elementstate> _elementstate;
      std::shared_ptr<systemstate> _systemstate;

   protected:
      /* @brief constructor
       * @param sys the system this device is part of
       * @param name the symbolic name of this instance for reporting purposes
       * @param latency the latency of this element in ticks
       * @param ninputs the number of inputs for this element
       * @param noutput the number of outputs for this element
       * @param type the type of this element (e.g., "clock", "and", "mux")
       * @process a lambda that is called to process this element
       * to the next state
       * @param generateC a lambda that is called when C code for this
       * element is needed.
       */
      element(
         std::shared_ptr<systemstate> sys, const std::string& name, uint32_t latency,
         uint32_t ninputs, uint32_t noutputs, const std::string& type,
         std::function<void(systemstate*, elementstate*)> process,
         std::function<gencdata(genclass, const elementstate*)> generateC);

   public:
      virtual ~element() {}

      /** Set the latency of this element in clock cycles.
       * The effects of changing inputs is only seen after latency clockticks.
       */
      void setlatency(uint32_t latency);

      /** Get the latency of this element in clock cycles */
      uint32_t getlatency() const;

      /** Get the symbolic name for this element assigned during creation */
      const std::string& name() const;

      /** @return the total number of input bits for this element */
      uint32_t getninputs() const;

      /** @return the total number of output bits for this element */
      uint32_t getnoutputs() const;

      /* @brief convenience method, returns an always low wire */
      wire low() const;

      /* @brief convenience method, returns an always high wire */
      wire high() const;

      /* @brief convenience method, returns an always undefined wire */
      wire undefined() const;

      /* @returns the system used by this element. */
      sim::system system() const;

   protected:

      /** @return the system associated with this element */
      std::shared_ptr<systemstate> getsystemstate() const;

      /* @brief set inputs for this element to the wires from a vector
       * this method will throw if the index exceeds the number of inputs
       * for this element.
       * @param firstidx the raw input index to connect the wire
       * @param inputs the vector wires to connect
       */
      void _setinputs(uint32_t firstidx, const vector& inputs);
      void _setinput(uint32_t idx, const wire& input);
      void _setinputs(const wire& w1);
      void _setinputs(const wire& w1, const wire& w2);
      void _setinputs(const wire& w1, const wire& w2, const wire& w3);
      void _setinputs(const wire& w1, const wire& w2, const wire& w3, const wire& w4);
      void _setinputs(const vector& inputs);

      void _addinputs(const vector& source);

      /* @brief set custom element data that does not fit in the
       * inputs & output collection
       * @param data an object derived from elementdata;
       */
      void setelementdata(elementdata* data);

      /* @brief retrieve the custom element data.
       * @param T the expected datatype
       * @returns the elementdata or nullptr if it did not exist.
       */
      template <typename T>
         requires std::derived_from<T, elementdata>
      T* getelementdata() const { return (T*)_elementstate->data; }

      /* @returns the selected input wire */
      wire _getinput(uint32_t idx) const;

      /* @brief construct a vector from the inputs.
       * the retrieved number of bits must not exceed the available inputs.
       * @param offset the first input to add to the vector
       * @param n the number of bits in the vector.
       * @returns a newly created vectvor representing the selected input bits
       */
      vector _getinputvector(uint32_t offset, uint32_t n) const;

      /* @returns the selected output wire */
      wire _getoutput(uint32_t idx) const;

      /* @brief construct a vector from the outputs.
       * the retrieved number of bits must not exceed the available outputs.
       * @param offset the first input to add to the vector
       * @param n the number of bits in the vector.
       * @returns a newly created vectvor representing the selected input bits
       */
      vector _getoutputvector(uint32_t offset, uint32_t n) const;

      wirestate getwirestate(const wire& wire) const;
      void setwirestate(const wire& wire, wirestate state);
      void setwirestate(const wire& wire, wirestate state, uint32_t latency);

      /* @brief placeholder to be specified by the derived element.
       * this method must perform input to output processing specific for this
       * element
       */
      virtual std::function<void(systemstate*, elementstate*)> process();

      /* @brief placeholder to be specified by the derived element.
       * @returns lambda that is used to generate the C code for a
       * standalone C implementation.
       */
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

#include "systemstate.h"
#include "vector.h"

inline sim::element::element(
   std::shared_ptr<systemstate> sys, const std::string& name, uint32_t latency,
   uint32_t ninputs, uint32_t noutputs, const std::string& type,
   std::function<void(systemstate*, elementstate*)> process,
   std::function<gencdata(genclass, const elementstate*)> generateC)
{
   _systemstate = sys;
   _elementstate = std::make_shared<elementstate>();

   _elementstate->process = process;
   _elementstate->generateC = generateC;
   _elementstate->name = name;
   setlatency(latency);

   sys->registerelement(_elementstate);
   while (ninputs-- > 0)
   {
      _elementstate->inputs.push_back(_systemstate->undefinedwire());
   }
   while (noutputs-- > 0)
   {
      _elementstate->outputs.push_back(sys->createwire(wirestate::undefined()));
   }
   _elementstate->type = type;
}

inline void sim::element::setlatency(uint32_t latency)
{
   auto min = 1u;// _state->type == simtype::input ? 0u : 1u;
   _elementstate->latency = std::max(min, latency);
}

inline std::uint32_t sim::element::getlatency() const
{
   return _elementstate->latency;
}

inline const std::string& sim::element::name() const
{
   return _elementstate->name;
}

inline std::uint32_t sim::element::getninputs() const
{
   return (uint32_t)_elementstate->inputs.size();
}

inline std::uint32_t sim::element::getnoutputs() const
{
   return (uint32_t)_elementstate->outputs.size();
}

inline std::shared_ptr<sim::systemstate> sim::element::getsystemstate() const
{
   return _systemstate;
}

inline sim::wire sim::element::low() const
{
   return system().low();
}

inline sim::wire sim::element::high() const
{
   return system().high();
}

inline sim::wire sim::element::undefined() const
{
   return system().undefined();
}

inline sim::system sim::element::system() const
{
   return sim::system(_systemstate);
}

inline void sim::element::_setinput(std::uint32_t idx, const wire& input)
{
   if (idx >= getninputs())
      throw std::invalid_argument("element input index='" + std::to_string(idx) + "' is out of range");

   _systemstate->verifySame(input.system().state());
   _elementstate->inputs[idx] = input.id();
}

inline void sim::element::_setinputs(const wire& w1)
{
   _setinputs(0, { w1 });
}

inline void sim::element::_setinputs(const wire& w1, const wire& w2)
{
   _setinputs(0, { w1,w2 });
}

inline void sim::element::_setinputs(const wire& w1, const wire& w2, const wire& w3)
{
   _setinputs(0, { w1,w2,w3 });
}

inline void sim::element::_setinputs(const wire& w1, const wire& w2, const wire& w3, const wire& w4)
{
   _setinputs(0, { w1,w2,w3,w4 });
}

inline void sim::element::_setinputs(const vector& inputs)
{
   _setinputs(0, inputs);
}

inline void sim::element::_addinputs(const vector& inputs)
{
   _elementstate->inputs.insert(
      _elementstate->inputs.begin(),
      inputs.wireids().begin(), inputs.wireids().end());
}

inline sim::wire sim::element::_getinput(std::uint32_t idx) const
{
   return wire(_systemstate, _elementstate->inputs[idx]);
}

inline void sim::element::_setinputs(std::uint32_t offset, const vector& inputs)
{
   auto n = offset + inputs.size();
   if (n > getninputs())
      throw std::invalid_argument("element input index='" + std::to_string(n) + "' is out of range");

   for (auto i = 0u; i < inputs.size(); ++i)
   {
      _setinput(offset + i, inputs[i]);
   }
}

inline void sim::element::setelementdata(elementdata* data)
{
   _elementstate->data = data;
}

inline sim::vector sim::element::_getinputvector(std::uint32_t offset, std::uint32_t n) const
{
   if (offset + n > getninputs())
      throw std::invalid_argument("element inputvector range='" + std::to_string(offset + n) + "," + std::to_string(offset + n) + "' is out of range");

   return sim::vector(
      system(),
      std::vector<uint32_t>(_elementstate->inputs.begin() + offset, _elementstate->inputs.begin() + offset + n));
}

inline sim::wire sim::element::_getoutput(std::uint32_t idx) const
{
   if (idx >= _elementstate->outputs.size())
      throw std::invalid_argument("element output index='" + std::to_string(idx) + "' is out of range");
   return system().getwire(_elementstate->outputs[idx]);
}

inline sim::vector sim::element::_getoutputvector(std::uint32_t offset, std::uint32_t n) const
{
   if (offset + n > getnoutputs())
      throw std::invalid_argument("element outputvector range='" + std::to_string(offset + n) + "," + std::to_string(offset + n) + "' is out of range");

   return sim::vector(
      system(),
      std::vector<uint32_t>(_elementstate->outputs.begin() + offset, _elementstate->outputs.begin() + offset + n));
}

inline sim::wirestate sim::element::getwirestate(const wire& wire) const
{
   return system().getwirestate(wire);
}

inline void sim::element::setwirestate(const wire& wire, wirestate state)
{
   system().setwirestate(wire, state);
}

inline void sim::element::setwirestate(const wire& wire, wirestate state, uint32_t latency)
{
   system().setwirestate(wire, state, latency);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::element::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element) {};
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::element::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::InitCode:
      case genclass::TypeCode:
         return gencdata{};
      case genclass::Code:
         if (element)
            throw std::runtime_error("element::generateC not implemented for element type='" + element->type + "'");
         return gencdata{};
      }
      return gencdata{};
   };
}

#endif
