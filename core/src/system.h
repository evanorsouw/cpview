
#ifndef _SYSTEM_H_
#define _SYSTEM_H_

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>

namespace sim
{
   class clock;
   class elementstate;
   class systemstate;
   class wallclock;
   class wire;
   class wirestate;

   /* @brief Class wrapping the state of an entire digital circuit adding clock and timing logic
    * Given an average digital circuitry, typically 1 system instance exists.
    */
   class system
   {
   private:
      std::shared_ptr<systemstate> _state;

   public:
      system();
      system(std::shared_ptr<systemstate> state);
      system(const system& rhs) = default;

      bool operator==(const system& rhs) const;
      void assertSame(const system& rhs) const;

      /* @returns a wire that is always logic 0 */
      wire low() const;

      /* @returns a wire that is always logic 1 */
      wire high() const;

      /* @returns a wire that always has an undefined level. */
      wire undefined() const;

      /* @brief Creates a new wire to be used somewhere in the circuit.
       * @param initialstate the initial state of the wire like 0, 1 or undefined
       * @returns the allocated wire
       */
      wire createwire(wirestate initialstate);
      wire createwire();

      wire getwire(std::uint32_t idx) const;
      wirestate getwirestate(const wire& wire) const;

      void setwirestate(const wire& wire, wirestate state) const;

      void setwirestate(const wire& wire, wirestate state, std::uint32_t latency) const;

      wallclock now() const;
      void step(std::uint32_t ticks);
      void stepUntil(wallclock targettime);
      wallclock stepTillStable();
      void stepRisingEdges(const wire& clk, int n = 1);
      void stepTillClockedCondition(const wire& clk, std::function<bool()> condition);
      std::shared_ptr<systemstate> state() const;

      void generateC(std::ostream& s) const;

   private:
      void processAllElements();
      void updateWireStatesForTime();
      wallclock findTimeWhenAnyWireBecomesStable() const;
      elementstate* getClockForWire(const wire& clk) const;
      void stepRisingEdges(const elementstate* clk, int n);
   };
}

#include "systemstate.h"
#include "wire.h"

inline sim::system::system()
{
   _state = std::make_shared<systemstate>();
}

inline sim::system::system(std::shared_ptr<systemstate> state)
{
   _state = state;
}

inline bool sim::system::operator==(const system& rhs) const
{
   return state() == rhs.state();
}

inline void sim::system::assertSame(const system& rhs) const
{
   if (state() == rhs.state())
      return;
   throw std::runtime_error("combining different systems not possible");
}

inline sim::wire sim::system::low() const
{
   return wire(_state, _state->lowwire());
}

inline sim::wire sim::system::high() const
{
   return wire(_state, _state->highwire());
}

inline sim::wire sim::system::undefined() const
{
   return wire(_state, _state->undefinedwire());
}

inline sim::wire sim::system::createwire(wirestate initialstate)
{
   return wire(_state, _state->createwire(initialstate));
}

inline sim::wire sim::system::createwire()
{
   return createwire(wirestate::undefined());
}

inline sim::wire sim::system::getwire(std::uint32_t idx) const
{
   return wire(_state, idx);
}

inline sim::wirestate sim::system::getwirestate(const wire& wire) const
{
   return _state->getwirestate(wire.id());
}

inline void sim::system::setwirestate(const wire& wire, wirestate state) const
{
   if (wire.id() <= 2)
      throw std::invalid_argument("setwirestate cannot change state of fixed wire='" + std::to_string(wire.id()) + "'");

   _state->setwirestate(wire.id(), state);
}

inline void sim::system::setwirestate(const wire& wire, wirestate state, std::uint32_t latency) const
{
   if (wire.id() <= 2)
      throw std::invalid_argument("setwirestate cannot change state of fixed wire='" + std::to_string(wire.id()) + "'");

   _state->setwirestate(wire.id(), state, _state->now() + latency);
}

inline sim::wallclock sim::system::now() const
{
   return _state->now();
}

inline void sim::system::step(std::uint32_t ticks)
{
   stepUntil(now() + ticks);
}

inline void sim::system::stepUntil(wallclock targettime)
{
   for (;;)
   {
      updateWireStatesForTime();
      processAllElements();
      auto nextnow = findTimeWhenAnyWireBecomesStable();
      if (nextnow >= targettime)
         break;
      _state->now(nextnow);
   }
   _state->now(targettime);
}

inline sim::wallclock sim::system::stepTillStable()
{
   for (;;)
   {
      updateWireStatesForTime();
      processAllElements();
      auto nextnow = findTimeWhenAnyWireBecomesStable();
      if (nextnow == wallclock::max())
         break;
      _state->now(nextnow);
   }
   return _state->now();
}

inline void sim::system::stepRisingEdges(const wire& clk, int n)
{
   _state->verifySame(clk.system().state());
   auto clock = getClockForWire(clk);
   stepRisingEdges(clock, n);
}

inline void sim::system::stepTillClockedCondition(const wire& clk, std::function<bool()> condition)
{
   _state->verifySame(clk.system().state());
   auto clock = getClockForWire(clk);
   do
   {
      stepRisingEdges(clock, 1);
   } while (!condition());
}

inline std::shared_ptr<sim::systemstate> sim::system::state() const
{
   return _state;
}

inline void sim::system::generateC(std::ostream& dst) const
{
   auto indent = 0;
   dst << "";
}

inline void sim::system::processAllElements()
{
   auto& elements = _state->elements();
   std::for_each(elements.begin(), elements.end(), [&](std::shared_ptr<elementstate> element) {
      element->process(_state.get(), element.get());
      });
}

inline void sim::system::updateWireStatesForTime()
{
   auto& wires = _state->wirestates();
   std::for_each(wires.begin(), wires.end(), [&](timedwirestate& w) {
      w.updateForTime(_state->now());
      });
}

inline sim::wallclock sim::system::findTimeWhenAnyWireBecomesStable() const
{
   auto now = _state->now();
   auto nextstable = wallclock::max();
   auto& wires = _state->wirestates();
   std::for_each(wires.begin(), wires.end(), [&](timedwirestate& w) {
      auto next = w.whennext();
      if (next > now && next < nextstable)
      {
         nextstable = next;
      }
      });
   return nextstable;
}

inline sim::elementstate* sim::system::getClockForWire(const wire& clk) const
{
   auto& elements = _state->elements();
   auto itmatch = std::find_if(elements.begin(), elements.end(), [&](std::shared_ptr<elementstate> element) {
      return element->is_clock && element->outputs[0] == clk.id();
      });
   if (itmatch == elements.end())
      throw std::runtime_error((std::string("wire='") + std::to_string(clk.id()) + "' is not a clock").c_str());
   return itmatch->get();
}

inline void sim::system::stepRisingEdges(const elementstate* clk, int n)
{
   while (n-- > 0)
   {
      auto tickstogo = 0ll;
      auto ticksinclockcycle = _state->now().ticks() % clk->latency;
      if (ticksinclockcycle < clk->latency / 2)
      {
         tickstogo = clk->latency / 2 - ticksinclockcycle;
      }
      else
      {
         tickstogo = clk->latency - ticksinclockcycle + clk->latency / 2;
      }
      auto targettime = _state->now() + tickstogo;
      stepUntil(targettime);
   }
}

#endif
