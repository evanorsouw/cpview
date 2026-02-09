
#ifndef _SYSTEM_H_
#define _SYSTEM_H_

#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <set>

#include "codegen.h"
#include "helpers.h"
#include "irdata.h"
#include "undefinedbehavior.h"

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

      /* @brief set the undefined behavior when running a system that encounters
       * an input that is undefined (open/shorted).
       * @param behavior the behavior to use from here on.
       * @return this for chaining.
       */
      system& whenundefined(undefinedbehavior behavior);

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

      /* @brief generate C file that can run the current model stand-alone.
       * @param dst the destination for the generate C code
       * @param clk the wire that is interpreted as clock
       * @param optimize when true, the generated code is optimized
       */
      void generateC(std::ostream& dst, const wire& clk, bool optimize = true);

   private:
      void processAllElements();
      void updateWireStatesForTime();
      wallclock findTimeWhenAnyWireBecomesStable() const;
      elementstate* getClockForWire(const wire& clk) const;
      void stepRisingEdges(const elementstate* clk, int n);
      void generateCLine(std::ostream& dst, int indent, const std::string& line);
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

inline sim::system& sim::system::whenundefined(undefinedbehavior behavior) 
{ 
   _state->_undefinedbehavior = behavior; 
   return *this; 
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

inline void sim::system::generateC(std::ostream& dst, const sim::wire& clock, bool optimize)
{
   _state->verifySame(clock.system().state());

   auto nwires = std::to_string((_state->wirestates().size() + 1) / 2);
   generateCLine(dst, 0, 
      "\n\n#include <cstdint>\n"
      "#include <cstring>\n\n");
   generateCLine(dst, 0, "uint8_t wires1[" + nwires + "];");
   generateCLine(dst, 0, "uint8_t wires2[" + nwires + "];");
   generateCLine(dst, 0, R"(
      uint8_t* wiresnow = wires1;
      uint8_t* wiresnxt = wires2;
      static bool stable;
      )");

   generateCLine(dst, 0, R"(
      static inline int get(uint16_t idx)
      {
         return (wiresnow[idx / 4] >> ((idx & 3) * 2)) & 0b01;
      }

      static inline int isrising(uint16_t idx)
      {
         return ((wiresnow[idx / 4] >> ((idx & 3) * 2)) & 0b11) == 0b01;
      }

      static inline int isfalling(uint16_t idx)
      {
         return ((wiresnow[idx / 4] >> ((idx & 3) * 2)) & 0b11) == 0b10;
      }

      static inline void set(uint8_t *wirestore, uint16_t idx, int state)
      {
         state = state ? 1 : 0;
         if (get(idx) != state)
         {
            stable = false;
            auto wnow = wirestore[idx / 4];
            wnow &= ~(0x3 << ((idx & 3) * 2));
            wnow |= (state << ((idx &3) * 2));
            wirestore[idx / 4] = wnow;
         }
      }

      static inline void set(uint16_t idx, int state)
      {
         return set(wiresnxt, idx, state);
      }
   )");

   // Generate the code tree
   std::vector<std::pair<elementstate*,sim::irdata>> ccodes;
   for (auto &element : _state->elements())
   {
      if (element->type == "part")
         continue;
      auto data = element->generateC(element.get());
      ccodes.push_back(std::make_pair(element.get(), data));
   }

   std::map<uint32_t, uint32_t> idremap;
   if (optimize)
   {
      std::vector<std::pair<bool, codegen::pnode>> nodes;
      for (int i = 0; i < ccodes.size(); ++i)
      {
         auto conditional = ccodes[i].second.clockid != 0;
         nodes.push_back(std::make_pair(conditional, ccodes[i].second.code));
      }
      idremap = optimizeIRCode(nodes);
      for (int i = 0; i < ccodes.size(); ++i)
      {
         ccodes[i].second.code = nodes[i].second;
      }
   }

   // Generate the shared variables
   for (auto kv : ccodes)
   {
      if (kv.second.vars)
      {
         generateCLine(dst, 0, kv.second.vars->toC());
      }
   }

   // Generate the code representing the digital system
   generateCLine(dst, 0, "\n\nstatic void ds_step()\n{\n");
   std::map<int, std::vector<std::string>> clockelements;
   for (auto [element, data] : ccodes)
   {
      if (data.code && dynamic_cast<sim::codegen::initnode*>(data.code.get()))
         continue;

      auto source = data.code ? data.code->toC() : "";
      if (source.empty())
         continue;

      auto code = "// " + element->type + " (" + element->name + ")\n" + source;
      if (data.clockid != 0)
      {
         auto cid = data.clockid;
         if (idremap.contains(cid))
            cid = idremap[cid];
         clockelements[cid].push_back(code);
      }
      else
      {
         generateCLine(dst, 1, code);
      }
   }
   for (auto [clockid, codelines] : clockelements)
   {
      generateCLine(dst, 1, "if (isrising(" + std::to_string(clockid) + "))\n{\n");
      for (auto line : codelines)
      {
         generateCLine(dst, 2, line);
      }
      generateCLine(dst, 1, "}");
   }
   generateCLine(dst, 0, "}\n\n");

   generateCLine(dst, 0, R"(
      static uint32_t ds_step_till_stable()
      {
         uint32_t n = 0;     
         do
         {
            stable = true;
            for (size_t i = 0; i < sizeof(wires1); ++i)
            {
               auto cur = wiresnow[i] & 0b01010101;
               wiresnxt[i] = (cur << 1) | cur;
            }
            ds_step();
            auto tmp = wiresnow;
            wiresnow = wiresnxt;
            wiresnxt = tmp;
            n++;
         } 
         while (!stable);
         return n;  
      }
      )");

   generateCLine(dst, 0, "uint32_t ds_clock()\n{\n");
   generateCLine(dst, 1, "set(wiresnow, " + std::to_string(clock.id()) + ", 0);");
   generateCLine(dst, 1, "auto n = ds_step_till_stable();");
   generateCLine(dst, 1, "set(wiresnow, " + std::to_string(clock.id()) + ", 1);");
   generateCLine(dst, 1, R"(
         n += ds_step_till_stable();
         return n;)");
   generateCLine(dst, 0, "}\n\n");

   // Generate ds_init() with InitCode from all elements
   generateCLine(dst, 0, "void ds_init()\n{");
   generateCLine(dst, 1, "wiresnow = wires1;");
   generateCLine(dst, 1, "wiresnxt = wires2;");
   generateCLine(dst, 1, "memset(wires1, 0, sizeof(wires1));");
   generateCLine(dst, 1, "set(wiresnow, 0, 0);");
   generateCLine(dst, 1, "set(wiresnow, 1, 1);");

   for (auto kv : ccodes)
   {
      if (kv.second.init)
      {
         auto element = kv.first;
         generateCLine(dst, 1, "// " + element->type + " (" + element->name + ") init\n");
         generateCLine(dst, 1, kv.second.init->toC());
      }
   }

   generateCLine(dst, 0, "}\n\n");

   // Generate wire export getters
   for (auto [name, wireid] : _state->wireexports())
   {
      if (idremap.contains(wireid))
         wireid = idremap[wireid];
      generateCLine(dst, 0, "int ds_get_" + name + "()\n{\n   return get(" + std::to_string(wireid) + ");\n}\n\n");
   }

   // Generate vector export getters
   for (const auto& [name, wireids] : _state->vectorexports())
   {
      std::string rettype = typeforsize(wireids.size(), 32);
      std::string mask = "1" + std::string(wireids.size() - 1, '0');
      std::string initvalue;
      std::string sum;
      for (size_t i = wireids.size(); i-- > 0; )
      {
         initvalue += (wireids[i] == 1) ? '1' : '0';
         if (wireids[i] > 2)
         {
            sum += "   if (get(" + std::to_string(wireids[i]) + ")) v |= 0b" + mask + ";\n";
         }
         mask = "0" + mask.substr(0, wireids.size() - 1);
      }
      auto body = rettype + " ds_get_" + name + "()\n{\n";
      body += "   " + rettype + " v = 0b" + initvalue + ";\n";
      body += sum;
      body += "   return v;\n}\n\n";
      generateCLine(dst, 0, "\n" + body);
   }

   // Generate memory getters and setters
   for (const auto& [name, dim] : _state->memoryexports())
   {
      auto& [elementid, alines, dlines] = dim;
      auto atype = typeforsize(alines, 32);
      auto dtype = typeforsize(dlines, 8);
      auto amask = "0b" + std::string(alines, '1');

      auto getter =
         dtype + " ds_get_" + name + "(" + atype + " address)\n"
         "{\n"
         "   return mem" + std::to_string(elementid) + "[address&" + amask + "];\n"
         "}\n\n";
      generateCLine(dst, 0, getter);

      auto setter =
         "void ds_set_" + name + "(" + atype + " address, " + dtype + " data)\n"
         "{\n"
         "   mem" + std::to_string(elementid) + "[address&" + amask + "] = data;\n"
         "}\n\n";
      generateCLine(dst, 0, setter);

      auto interceptor =
         "void ds_intercept_" + name + "(void(*interceptor)(" + atype + " address, " + dtype + " data))\n"
         "{\n"
         "   mem" + std::to_string(elementid) + "interceptor = interceptor;\n"
         "}\n\n";
      generateCLine(dst, 0, interceptor);
   }

   // Generate wire import setters
   for (const auto& [name, wireid] : _state->wireimports())
   {
      generateCLine(dst, 0, "void ds_set_" + name + "(int v)\n{\n   set(wiresnow, " + std::to_string(wireid) + ", v);\n}\n\n");
   }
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
      return element->type == "clock" && element->outputs[0] == clk.id();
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

inline void sim::system::generateCLine(std::ostream& dst, int indent, const std::string& source)
{
   std::vector<std::string> lines;
   std::istringstream iss(source);
   bool first = true;
   bool gotindent = false;
   size_t indent1 = 0;
   for (std::string line; std::getline(iss, line); )
   {
      if (!gotindent && !line.empty()) 
      {
         indent1 = std::max(size_t(0), line.find_first_not_of(" \t"));
         gotindent = true;
      }
      line.erase(0, indent1);
      if (!line.empty() || !first)
      {
         dst << std::string(indent * 3, ' ') << line << "\n";
      }
      first = false;
   }
}

#endif
