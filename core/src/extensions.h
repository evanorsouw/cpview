
#ifndef _EXTENSIONS_H_
#define _EXTENSIONS_H_

#include <optional>
#include <ostream>
#include <type_traits>
#include <vector>

#include "uint128.h"

namespace sim
{
   class vector;
   class wire;
   class system;

   /* @brief concept that is true when the type can be used as a vector. */
   template<class T>
   concept is_vector_like =
      std::same_as<T, sim::vector> ||
      requires(const T v) {
         { v.q() } -> std::same_as<sim::vector>;
   };

   /* @brief concept that is true when the type can be used as a wire. */
   template<class T>
   concept is_wire_like =
      requires(const T w) {
         { w.q() } -> std::same_as<wire>;
   };

   template<is_vector_like T>
   static void appendwireids(std::vector<uint32_t>& dst, const T& v)
   {
      if constexpr (std::is_same_v<T, sim::vector>)
      {
         dst.insert(dst.end(), v.wireids().begin(), v.wireids().end());
      }
      else
      {
         auto vc = v.q();
         dst.insert(dst.end(), vc.wireids().begin(), vc.wireids().end());
      }
   }

   /* @brief append 2 vectors
    * @param v1 the vector becoming the LSB
    * @param v2 the vector becoming the MSB
    * @returns a new combined vector.
    */
   template<is_vector_like T1, is_vector_like T2>
   vector append(const T1& v1, const T2& v0)
   {
      v1.system().assertSame(v0.system());
      std::vector<uint32_t> wireids;
      appendwireids(wireids, v0);
      appendwireids(wireids, v1);
      return vector(v1.system(), wireids);
   }

   /* @brief append 2 wires into a vector
    * @param w1 the wire becoming the MSB
    * @param w0 the wire becoming the LSB
    * @returns a new combined vector.
    */
   template<is_wire_like T1, is_wire_like T2>
   vector append(const T1& w1, const T2& w0)
   {
      return vector({ w1,w0 });
   };

   /* @brief append a wire to a vector
    * @param v1 the vector becomes MSB
    * @param w0 the wire, becomes LSB
    * @returns a new combined vector.
    */
   template<is_vector_like T1, is_wire_like T2>
   vector append(const T1& v1, const T2& w0)
   {
      v1.system().assertSame(w0.system());
      std::vector<uint32_t> wireids;
      wireids.push_back(w0.q().id());
      appendwireids(wireids, v1);
      return vector(v1.system(), wireids);
   };

   /* @brief append a vector to a wire
    * @param w the wire, becomes MSB
    * @param v the vector, appended as LSB
    * @returns a new combined vector.
    */
   template<is_wire_like T1, is_vector_like T2>
   vector append(const T1& w1, const T2& v0)
   {
      v0.system().assertSame(w1.system());
      std::vector<uint32_t> wireids;
      appendwireids(wireids, v0);
      wireids.push_back(w1.q().id());
      return vector(v0.system(), wireids);
   };

   /* @brief create a new vector by extending an existing one
    * @param n the total size of the new vector (must be >= than the size of the vector).
    * @returns a new extended vector.
    */
   template<is_vector_like T>
   vector extend(const T& v, uint32_t n)
   {
      if (n < v.size())
         throw std::invalid_argument("cannot extend vector to smaller size");
      return v.append(vector::fromLiteral(v.system(), n - v.size(), 0));
   }

   /* @brief create a new vector by extending an existing one
    * @param n the total size of the new vector (must be >= than the size of the vector).
    * @returns a new extended vector.
    */
   template<is_wire_like T>
   vector extend(const T& w, uint32_t n)
   {
      if (n < 1)
         throw std::invalid_argument("cannot extend wire to 0");
      return w.append(vector::fromLiteral(w.system(), n - 1, 0));
   }

   /* @brief create a new vector where the MSB is repeated to create a larger vector.
    * @param n the total size of the new vector (must be >= than the size of the current vector).
    * @returns a new sign-extended vector.
    */
   template<is_vector_like T>
   vector signextend(const T& v, uint32_t n)
   {
      if (n < v.size())
         throw std::invalid_argument("cannot extend vector to smaller size");

      std::vector<uint32_t> wireids;
      appendwireids(wireids, v);
      for (auto i = v.size(); i < n; ++i)
      {
         wireids.push_back(v[v.size() - 1].id());
      }
      return vector(v.system(), wireids);
   }

   /* @brief create a new vector where the MSB is repeated to create a larger vector.
    * @param n the total size of the new vector (must be >= than the size of the current vector).
    * @returns a new sign-extended vector.
    */
   template<is_wire_like T>
   vector signextend(const T& w, uint32_t n)
   {
      if (n < 1)
         throw std::invalid_argument("cannot extend wire to less then 1");

      std::vector<uint32_t> wireids;
      wireids.push_back(w.q().id());
      for (auto i = 1u; i < n; ++i)
      {
         wireids.push_back(w.q().id());
      }
      return vector(w.system(), wireids);
   }

   /* @brief create a new vector from the subset of input. e.g. sub(2,3) returns a vector with bits [4,3,2]
    * @param start bit-index of first lsb bit
    * @param len number of bits to take.
    */
   template<is_vector_like T>
   vector sub(const T& v, uint32_t start, uint32_t len)
   {
      if (start + len > v.size())
         throw std::invalid_argument("vector sub arguments exceed vector size");

      std::vector<uint32_t> wireids;
      for (auto i = 0u; i < len; ++i)
      {
         wireids.push_back(v[start + i].id());
      }
      return vector(v.system(), wireids);
   }

   template<is_vector_like T>
   std::ostream& operator<<(std::ostream& os, const T& v)
   {
      for (auto i = v.size(); i-- > 0; )
      {
         os << v[i];
      }
      std::optional<uint128_t> opt;
      if constexpr (std::is_same_v<T, sim::vector>)
      {
         opt = v.template getvalue<uint128_t>();
      }
      else
      {
         opt = v.q().template getvalue<uint128_t>();
      }
      if (opt.has_value())
      {
         os << "(" << opt.value() << ")";
      }
      else
      {
         os << "(?)";
      }
      return os;
   }

   template<is_wire_like T>
   std::ostream& operator<<(std::ostream& os, const T& w)
   {
      auto state = w.q().state();
      if (state.isLogicHigh())
         os << "1";
      else if (state.isLogicLow())
         os << "0";
      else if (state.isShort())
         os << "x";
      else if (state.isOpen())
         os << "-";
      else
         os << "?";
      return os;
   }
}

/* @brief macro to be inserted into the class that behaves like a wire */
#define WIRE_EXTENSIONS_DECL() \
    vector append(const vector& v) const; \
    vector append(const wire& w) const; \
    vector prepend(const vector& v) const; \
    vector prepend(const wire& w) const; \
    vector extend(uint32_t n) const; \
    vector signextend(uint32_t n) const;

/* @brief macro to be inserted into the class that behaves like a vector */
#define VECTOR_EXTENSIONS_DECL() \
    WIRE_EXTENSIONS_DECL() \
    vector sub(uint32_t offset, uint32_t len) const;

/* @brief macro to be inserted behind the class definition for classes that have the WIRE_EXTENSIONS_DECL() included.
 * @param TYPE the fully qualified name of the class
 */
#define WIRE_EXTENSIONS_IMPL(TYPE) \
    inline sim::vector TYPE##::append(const sim::vector& v) const { return sim::append(v, *this); } \
    inline sim::vector TYPE##::append(const sim::wire& w) const { return sim::append(w, *this); } \
    inline sim::vector TYPE##::prepend(const sim::vector& v) const { return sim::append(*this, v); } \
    inline sim::vector TYPE##::prepend(const sim::wire& w) const { return sim::append(*this, w); } \
    inline sim::vector TYPE##::extend(uint32_t n) const { return sim::extend(*this, n); } \
    inline sim::vector TYPE##::signextend(uint32_t n) const { return sim::signextend(*this, n); } \

 /* @brief macro to be inserted behind the class definition for classes that have the VECTOR_EXTENSIONS_DECL() included.
  * @param TYPE the fully qualified name of the class
  */
#define VECTOR_EXTENSIONS_IMPL(TYPE) \
    WIRE_EXTENSIONS_IMPL(TYPE) \
    inline sim::vector TYPE##::sub(uint32_t offset, uint32_t len) const { return sim::sub(*this, offset, len); }

#endif
