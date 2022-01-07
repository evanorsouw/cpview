
#ifndef _VECTOR_H_
#define _VECTOR_H_

#include <memory>
#include <vector>

#include "system.h"
#include "wire.h"

namespace sim
{
    class vector
    {
    public:
        typedef typename std::vector<wire> vector_type;
        typedef typename vector_type::const_iterator const_iterator;

    private:
        std::shared_ptr<systemstate> _system;
        std::vector<wire> _bits;

    public:
        vector(const sim::vector& rhs) = default;
        vector(sim::system sys, uint32_t n);
        vector(wire i0) : vector({ i0 }) {}
        vector(wire i1, wire i0) : vector({ i1, i0 }) {}
        vector(wire i2, wire i1, wire i0) : vector({ i2,i1,i0 }) {}
        vector(wire i3, wire i2, wire i1, wire i0) : vector({ i3,i2,i1,i0 }) {}

        /** Construct a vector from provided wires
          * @param inputs input wires for this vector most significant first
          */
        vector(std::initializer_list<wire> inputs);

        /** @return a vetor instance from the provided value and size */
        static vector fromLiteral(sim::system sys, uint32_t n, uint64_t value) {
            return vector(sys, n).setvalue(value);
        }

        const_iterator begin() const noexcept { return _bits.cbegin(); }
        const_iterator end() const noexcept { return _bits.cend(); }

        vector operator &(const vector& rhs) const;
        vector operator |(const vector& rhs) const;
        vector operator ^(const vector& rhs) const;
        vector operator !() const;

        vector sub(uint32_t start, uint32_t len);
        vector append(wire w);
        vector prepend(wire w);

        /** Assigns a value to this vector. This replaces any wire connections that existed.
          * @param value the value to assign
          * @return this
          */
        sim::vector& setvalue(uint64_t value);

        /** @return the value of this vector when all bits are valid or -1 if at least 1 bit is undefined. */
        int64_t getvalue() const;

        /** @return the number of bits in this vector */
        uint32_t size() const { return (uint32_t)_bits.size(); }

        /** @param idx the 0-based bitindex into the vector.
          * @return the readonly writable wire for the bit-index
          */
        wire operator [](uint32_t idx) const { return _bits[idx]; }

        /** @param idx the 0-based bitindex into the vector.
          * @return the writable wire for the bit-index
          */
        wire& operator [](uint32_t idx) { return _bits[idx]; }

        /** @return the system associated with this component */
        system getsystem() const { return _system; }
    };
}

inline std::ostream& operator <<(std::ostream& s, const sim::vector& rhs)
{
    for (uint32_t i = rhs.size(); i-->0u;)
    {
        s << rhs[i];
    }
    s << "(" << rhs.getvalue() << ")";
    return s;
}

#endif
