
#ifndef _SYSTEMSTATE_H_
#define _SYSTEMSTATE_H_

#include <iomanip>
#include <map>
#include <memory>
#include <random>
#include <sstream>
#include <vector>

#include "elementstate.h"
#include "timedwirestate.h"
#include "wallclock.h"
#include "wirestate.h"

namespace sim
{
   /* @brief representing the overal state of a digital system, that is all
    * elements and wires involved in it.
    */
   class systemstate
   {
   private:
      std::uint32_t _idlow;
      std::uint32_t _idhigh;
      std::uint32_t _idundefined;

      std::vector<std::shared_ptr<elementstate>> _elements;
      std::vector<timedwirestate> _wirestates;
      wallclock _now;
      std::uint32_t _fluctuation = 1;

      std::map<std::string, std::uint32_t> _wireexports;
      std::map<std::string, std::vector<std::uint32_t>> _vectorexports;
      std::map<std::string, std::uint32_t> _wireimports;

   public:
      systemstate();

      /* @returns A shared wire that always has state undefined */
      std::uint32_t undefinedwire() const { return _idundefined; }

      /* @returns A shared wire that always has state low */
      std::uint32_t lowwire() const { return _idlow; }

      /* @returns A shared wire that always has state high */
      std::uint32_t highwire() const { return _idhigh; }

      wallclock now() const { return _now; }
      void now(wallclock when) { _now = when; }

      std::uint32_t fluctuation() const { return _fluctuation; }

      /* @brief create a unique new wire
       * @param initialstate the initial state of the new wire
       * @returns a new unique wire id
       */
      std::uint32_t createwire(const wirestate initialstate);

      wirestate getwirestate(std::uint32_t id) const { return _wirestates[id].get(); }
      void setwirestate(std::uint32_t id, wirestate state) { _wirestates[id].set(state); }
      void setwirestate(std::uint32_t id, wirestate state, const wallclock& when) { _wirestates[id].set(state, when); }

      const std::vector<std::shared_ptr<elementstate>>& elements() const { return _elements; }
      std::vector<std::shared_ptr<elementstate>>& elements() { return _elements; }

      const std::vector<timedwirestate>& wirestates() const { return _wirestates; }
      std::vector<timedwirestate>& wirestates() { return _wirestates; }

      void registerelement(std::shared_ptr<elementstate> element);
      void verifySame(std::shared_ptr<systemstate> state);

      uint64_t randombit()
      {
         static std::random_device rd;
         static std::mt19937 gen(rd());
         static std::uniform_int_distribution<> dis(0, 1);
         return dis(gen);
      }

      void exportwire(const std::string& name, std::uint32_t wireid);
      void exportvector(const std::string& name, const std::vector<std::uint32_t>& wireids);
      const std::map<std::string, std::uint32_t>& wireexports() const { return _wireexports; }
      const std::map<std::string, std::vector<std::uint32_t>>& vectorexports() const { return _vectorexports; }

      void importwire(const std::string& name, std::uint32_t wireid);
      const std::map<std::string, std::uint32_t>& wireimports() const { return _wireimports; }
   };
}

inline sim::systemstate::systemstate()
{
   _idlow = createwire(wirestate::low());
   _idhigh = createwire(wirestate::high());
   _idundefined = createwire(wirestate::undefined());
}

inline std::uint32_t sim::systemstate::createwire(const wirestate initialstate)
{
   auto id = (uint32_t)_wirestates.size();
   _wirestates.push_back(timedwirestate(initialstate));
   return id;
}

inline void sim::systemstate::registerelement(std::shared_ptr<elementstate> element)
{
   element->id = (uint32_t)_elements.size();

   if (element->name.empty() || element->name[0] == '/')
   {
      std::stringstream ss;
      ss << "unnamed" << std::setfill('0') << std::setw(4) << element->id;
      element->name = ss.str();
   }
   else
   {
      for (auto i = 0u; i < _elements.size(); ++i)
      {
         if (_elements[i]->name == element->name)
            throw std::invalid_argument("a element with name='" + element->name + "' already exists");
      }
   }
   _elements.push_back(element);
}

inline void sim::systemstate::verifySame(std::shared_ptr<systemstate> state)
{
   if (state.get() != this)
      throw std::invalid_argument("attempt to combine different systems");
}

inline void sim::systemstate::exportwire(const std::string& name, std::uint32_t wireid)
{
   if (_wireexports.contains(name))
      throw std::invalid_argument("wire export with name='" + name + "' already exists");
   if (_vectorexports.contains(name))
      throw std::invalid_argument("vector export with name='" + name + "' already exists");
   _wireexports[name] = wireid;
}

inline void sim::systemstate::exportvector(const std::string& name, const std::vector<std::uint32_t>& wireids)
{
   if (_wireexports.contains(name))
      throw std::invalid_argument("wire export with name='" + name + "' already exists");
   if (_vectorexports.contains(name))
      throw std::invalid_argument("vector export with name='" + name + "' already exists");
   _vectorexports[name] = wireids;
}

inline void sim::systemstate::importwire(const std::string& name, std::uint32_t wireid)
{
   if (_wireimports.contains(name))
      throw std::invalid_argument("wire import with name='" + name + "' already exists");
   _wireimports[name] = wireid;
}

#endif
