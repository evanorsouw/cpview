
#ifndef _VECTOR_H_
#define _VECTOR_H_

#include <cstdint>
#include <iomanip>
#include <memory>
#include <optional>
#include <vector>

#include "elementdata.h"
#include "extensions.h"
#include "systemstate.h"
#include "uint128.h"

namespace sim
{
   class wire;
   class system;

   /* @brief class that represents a collection of wires.
    * A vector remains fixed after construction both in size and the connected wires.
    */
   class vector
   {
      friend class element;

   private:
      std::vector<std::uint32_t> _wireids;
      std::shared_ptr<systemstate> _systemstate;

   public:
      vector(const vector& rhs) = default;

      /* @brief construct a vector with only undefined outputs. */
      explicit vector(const system& sys, uint32_t n);

      /* @brief construct a vector from a list of wire ids.
       * @param wireids as list of wires ids, LSB first
       */
      vector(const system& sys, const std::vector<uint32_t>& wireids);

      /* @brief construct a vector from single wire. */
      vector(const wire& i0);

      /* @brief construct a vector from 2 wires. */
      vector(const wire& i1, const wire& i0);

      /* @brief construct a vector from 3 wires. */
      vector(const wire& i2, const wire& i1, const wire& i0);

      /* @brief construct a vector from 4 wires. */
      vector(const wire& i3, const wire& i2, const wire& i1, const wire& i0);

      /** Construct a vector from provided wires
        * @param inputs input wires for this vector MSB first
        */
      vector(const std::initializer_list<wire>& inputs);

      /* @return the system associated with this element */
      sim::system system() const;

      /* @retrun true if this vector is has the same set of wires as another vector */
      bool operator==(const vector& rhs) const { return _wireids == rhs._wireids; }

      /* @brief create a vector with a specific size initialized with a value.
       * @param sys the system this vector belongs to
       * @param n the size of the vector
       * @param the value for all bits. this value may not exceed the number
       * of bits in the vector. Negative values are allowed.
       * @return a vector of given size initialized with a fixed value.
       */
      template<typename T>
      static vector fromLiteral(const sim::system& sys, uint32_t n, T value);

      /* @brief returns the wires in this collection, note that internally
       * a wire is merely an id, the vector constructs a set of wire-instances
       * from it.
       * @returns the collection of wires in this vector
       */
      std::vector<wire> wires() const;

      /* @returns the collection of wire-ids in this vector */
      const std::vector<uint32_t>& wireids() const { return _wireids; }

      /* @brief return the value of a value as an integer.
       * @return the optional value of this vector the vector's size if the number of bits
       * fits in T and all bits are defined.
       */
      template<typename T>
      std::optional<T> getvalue() const;

      /* @brief convenience method to get the vector value as uint64_t.
       * @param fallback value to be returned when this vector has undefined bits.
       * @returns vector value when vector is completely defined or the fallback value otherwise.
       */
      template<typename T>
      T getvalue(const T& fallback) const;

      /* @brief convenience default method to return the vectors value as uint64_t */
      std::optional<uint64_t> getvalue() const { return getvalue<uint64_t>(); }

      /* @brief convenience default method to return uint64_t 
       * @param fallback value to be returned when this vector has undeifned bits.
       * @returns vector value when vector is completely defined or the fallback value otherwise.
       */
      uint64_t getvalue(uint64_t fallback) const;

      /* @return the number of bits in this vector */
      uint32_t size() const { return (uint32_t)_wireids.size(); }

      /* @brief acces s individual bits in this wire.
       * @param idx the 0-based bitindex into the vector.
       * @return a wire that can be used
       */
      const wire operator [](uint32_t idx) const;

      VECTOR_EXTENSIONS_DECL()
   };
}

#include "wire.h"
#include "system.h"

inline sim::vector::vector(const sim::system& sys, uint32_t n)
{
   _systemstate = sys.state();
   for (auto i = 0u; i < n; ++i)
   {
      _wireids.push_back(_systemstate->undefinedwire());
   }
}

inline sim::vector::vector(const sim::system& sys, const std::vector<uint32_t>& wireids)
{
   _systemstate = sys.state();
   _wireids = wireids;
}

inline sim::vector::vector(const wire& i0)
   : vector({ i0 })
{
}

inline sim::vector::vector(const wire& i1, const wire& i0)
   : vector({ i1, i0 })
{
}

inline sim::vector::vector(const wire& i2, const wire& i1, const wire& i0) :
   vector({ i2, i1, i0 })
{
}

inline sim::vector::vector(const wire& i3, const wire& i2, const wire& i1, const wire& i0)
   : vector({ i3, i2, i1, i0 })
{
}

inline sim::vector::vector(const std::initializer_list<wire>& inputs)
{
   if (inputs.size() == 0)
      throw std::invalid_argument("vector inputs cannot be empty");

   auto first = true;
   for (auto it = inputs.begin(); it != inputs.end(); it++)
   {
      if (first)
      {
         _systemstate = it->system().state();
         first = false;
      }
      else
      {
         _systemstate->verifySame(it->system().state());
      }
      _wireids.insert(_wireids.begin(), it->id());
   }
}

template<typename T>
inline sim::vector sim::vector::fromLiteral(const sim::system& sys, uint32_t n, T value)
{
   vector v(sys, n);
   for (auto i = 0u; i < n; ++i)
   {
      v._wireids[i] = (value & 1) ? sys.high().id() : sys.low().id();
      value >>= 1;
   }
   return v;
}

inline std::vector<sim::wire> sim::vector::wires() const
{
   std::vector<wire> wires;
   std::transform(_wireids.begin(), _wireids.end(), std::back_inserter(wires), [&](uint32_t id) {
      return wire(_systemstate, id);
      });
   return wires;
}

template<typename T>
std::optional<T> sim::vector::getvalue() const
{
   if (size() > sizeof(T) * 8)
      return std::optional<T>();

   T value = 0;
   for (auto i = _wireids.size(); i-- > 0; )
   {
      value <<= 1;
      auto bit = _systemstate->getwirestate(_wireids[i]).logicstate();
      if (bit == -1)
         return std::optional<T>();
      value |= bit;
   }
   return value;
}

template<typename T>
T sim::vector::getvalue(const T& fallback) const
{
   auto value = getvalue<T>();
   return value.has_value() ? value.value() : fallback;
}

inline std::uint64_t sim::vector::getvalue(std::uint64_t fallback) const
{ 
   auto value = getvalue<uint64_t>(); 
   return value.has_value() ? value.value() : fallback;
}

inline sim::system sim::vector::system() const
{
   return sim::system(_systemstate);
}

inline const sim::wire sim::vector::operator [](uint32_t idx) const
{
   return wire(_systemstate, _wireids[idx]);
}

#include "extensions_impl.h"
VECTOR_EXTENSIONS_IMPL(sim::vector)

#endif
