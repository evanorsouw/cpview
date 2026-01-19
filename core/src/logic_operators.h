
#ifndef _LOGIC_OPERATORS_H_
#define _LOGIC_OPERATORS_H_

#include <algorithm>

#include "extensions.h"
#include "land.h"
#include "lnot.h"
#include "lor.h"
#include "lxor.h"
#include "vector.h"
#include "wire.h"

namespace sim
{
   inline sim::wire operator &(const sim::wire& lhs, const sim::wire& rhs) { return sim::land(lhs, rhs).q(); }
   inline sim::wire operator |(const sim::wire& lhs, const sim::wire& rhs) { return sim::lor(lhs, rhs).q(); }
   inline sim::wire operator ^(const sim::wire& lhs, const sim::wire& rhs) { return sim::lxor(lhs, rhs).q(); }
   inline sim::wire operator !(const sim::wire& rhs) { return sim::lnot(rhs).q(); }

   /* @brief logical-AND a vector with an identically sized other
    * vector. The result is a new vector that represents the outputs
    * of an AND-gate between b0 of each vector, b1 of each vector etc.
    * @returns a new vector instance
    */
   inline sim::vector operator &(const sim::vector& lhs, const sim::vector& rhs)
   {
      if (lhs.size() != rhs.size())
         throw std::invalid_argument("vector size for and-ing must be equal");
      std::vector<uint32_t> anded;
      auto wires1 = lhs.wires();
      std::transform(
         wires1.begin(), wires1.end(), rhs.wires().begin(),
         std::back_inserter(anded),
         [](const wire& w1, const wire& w2) {
            return (w1 & w2).id();
         });
      return sim::vector(lhs.system(), anded);
   }

   /* @brief logical-OR a vector with an identically sized other
    * vector. The result is a new vector that represents the outputs
    * of an OR-gate between b0 of each vector, b1 of each vector etc.
    * @returns a new vector instance
    */
   inline sim::vector operator |(const sim::vector& lhs, const sim::vector& rhs)
   {
      if (lhs.size() != rhs.size())
         throw std::invalid_argument("vector size for or-ing must be equal");
      std::vector<uint32_t> ored;
      auto wires1 = lhs.wires();
      std::transform(
         wires1.begin(), wires1.end(), rhs.wires().begin(),
         std::back_inserter(ored),
         [](const wire& w1, const wire& w2) { return (w1 | w2).id(); });
      return sim::vector(lhs.system(), ored);
   }

   /* @brief logical-XOR a vector with an identically sized other
    * vector. The result is a new vector that represents the outputs
    * of an XOR-gate between b0 of each vector, b1 of each vector etc.
    * @returns a new vector instance
    */
   inline sim::vector operator ^(const sim::vector& lhs, const sim::vector& rhs)
   {
      if (lhs.size() != rhs.size())
         throw std::invalid_argument("vector size for xor-ing must be equal");
      std::vector<uint32_t> xored;
      auto wires1 = lhs.wires();
      std::transform(
         wires1.begin(), wires1.end(), rhs.wires().begin(),
         std::back_inserter(xored),
         [](const wire& w1, const wire& w2) { return (w1 ^ w2).id(); });
      return sim::vector(lhs.system(), xored);
   }

   /* @brief logical-NOT vector. The result is a new vector that
    * represents the outputs all bits individually inverted.
    * @returns a new vector instance
    */
   inline sim::vector operator !(const sim::vector& lhs)
   {
      std::vector<uint32_t> inverted;
      auto wires = lhs.wires();
      std::transform(
         wires.begin(), wires.end(),
         std::back_inserter(inverted),
         [](const wire& w) { return (!w).id(); });
      return sim::vector(lhs.system(), inverted);
   }
}

#endif

