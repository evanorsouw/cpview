
#ifndef _VECTOR_H_
#define _VECTOR_H_

#include <iomanip>
#include <memory>
#include <optional>
#include <vector>

#include "system.h"
#include "uint128.h"
#include "wire.h"

namespace sim
{
    /* @brief class that represents a collection of wires. 
     * A vector remains fixed in size after construction.
     * Its elements can be reconnected to different wires.
     */
    class vector
    {
    public:
        typedef typename std::vector<wire> vector_type;
        typedef typename vector_type::const_iterator const_iterator;

    private:
        std::shared_ptr<systemstate> _system;
        std::vector<wire> _bits;

    public:
        vector(const vector& rhs) = default;

        /* @brief construct a vector of given size and a clock system. */
        explicit vector(const system& sys, uint32_t n = 0);

        /* @brief construct a vector from single wire. */
        vector(const wire &i0) : vector({ i0 }) {}
        /* @brief construct a vector from 2 wires. */
        vector(const wire &i1, const wire &i0) : vector({ i1, i0 }) {}
        /* @brief construct a vector from 3 wires. */
        vector(const wire &i2, const wire &i1, const wire &i0) : vector({ i2,i1,i0 }) {}
        /* @brief construct a vector from 4 wires. */
        vector(const wire &i3, const wire &i2, const wire &i1, const wire &i0) : vector({ i3,i2,i1,i0 }) {}

        /** Construct a vector from provided wires
          * @param inputs input wires for this vector most significant first
          */
        vector(const std::initializer_list<wire> &inputs);

        /** @return a vector instance from the provided value and size */
        static vector fromLiteral(const system& sys, uint32_t n, uint64_t value) {
            return vector(sys, n).setvalue(value);
        }

        /** @return an all-low vector instance off given size */
        static vector allLow(const system& sys, uint32_t n) {
            return fromLiteral(sys, n, 0);
        }

        /** @return an all-low vector instance off given size */
        static vector allHigh(const system& sys, uint32_t n) {
            return fromLiteral(sys, n, -1);
        }

        const_iterator begin() const noexcept { return _bits.cbegin(); }
        const_iterator end() const noexcept { return _bits.cend(); }

        /* @brief logical-AND a vector with an identically sized other 
         * vector. The result is a new vector that represents the outputs
         * of an AND-gate between b0 of each vector, b1 of each vector etc.
         * @param rhs the other vector to AND with.
         * @returns a new vector instance
         */
        vector operator &(const vector& rhs) const;

        /* @brief logical-OR a vector with an identically sized other
         * vector. The result is a new vector that represents the outputs
         * of an OR-gate between b0 of each vector, b1 of each vector etc.
         * @param rhs the other vector to OR with.
         * @returns a new vector instance
         */
        vector operator |(const vector& rhs) const;

        /* @brief logical-XOR a vector with an identically sized other
         * vector. The result is a new vector that represents the outputs
         * of an XOR-gate between b0 of each vector, b1 of each vector etc.
         * @param rhs the other vector to XOR with.
         * @returns a new vector instance
         */
        vector operator ^(const vector& rhs) const;

        /* @brief logical-NOT vector. The result is a new vector that 
         * represents the outputs all bits individually inverted.
         * @returns a new vector instance
         */
        vector operator !() const;

        /* Return subset of the vector. e.g. sub(2,3) returns a vector with bits [4,3,2]
         * @param start bit-index of first lsb bit
         * @param len number of bits to take.
         */
        vector sub(uint32_t start, uint32_t len) const;

        /* returns a vector with an appended msb
         * @param w the wire to append
         */
        vector append(const wire &msb) const;

        /* returns a vector with another vector appended as msb
         * @param v the vector to append
         */
        vector append(const vector &msb) const;

    	/* returns a vector extended with a specific number of 0-bits
         * @param n the number of bits to add.
         */
        vector append(uint32_t n) const;

        /* returns a vector with a prepended lsb
         * @param w the wire to prepend
         */
        vector prepend(const wire &lsb) const;

        /* @returns a vector with another vector prepended as lsb
         * @param v the vector to prepend
         */
        vector prepend(const vector &lsb) const;

        /* @param size the size of the extended vector
         * @returns a vector where the msb extended with low() bits until requested size.
         */
        vector extendlow(uint32_t size) const;

        /* @returns a vector where the msb is repeated to create a larger vector.
         * @param size the size of the extended vector, may not be less that the
         * size of this vector.
         */
        vector signextend(uint32_t size) const;

        /* @brief Assigns a value to this vector. This replaces any wire connections that existed.
         * @param value the value to assign
         * @return this
         */
        vector& setvalue(sim::uint128_t value);

        /* @return the optional value of this vector when the vector's size <= 128 and all bits are defined. */
        std::optional<uint128_t> getvalue() const { return getvalue<uint128_t>(); }

        /* @return the optional value of this vector the vector's size < T and all bits are defined. */
        template<typename T>
        std::optional<T> getvalue() const
        {
            if (size() > sizeof(T) * 8)
                return std::optional<T>();

            T value = 0;
            for (auto i = _bits.size(); i-- > 0;)
            {
                value <<= 1;
                auto bit = _bits[i].state().logicstate();
                if (bit == -1)
                    return std::optional<T>();
                value |= bit;
            }
            return value;

        }

        /* @return the number of bits in this vector */
        uint32_t size() const { return (uint32_t)_bits.size(); }

        /* @param idx the 0-based bitindex into the vector.
         * @return the readonly writable wire for the bit-index
         */
        wire operator [](uint32_t idx) const { return _bits[idx]; }

        /* @param idx the 0-based bitindex into the vector.
         * @return the writable wire for the bit-index
         */
        wire& operator [](uint32_t idx) { return _bits[idx]; }

        /* @return the system associated with this component */
        system getsystem() const { return _system; }
    };
}

inline std::ostream& operator <<(std::ostream& s, const sim::vector& rhs)
{
    auto flags = s.flags();
    for (uint32_t i = rhs.size(); i-->0u;)
    {
        s << rhs[i];
    }
    auto nibbles = (rhs.size() + 3) / 4;
    auto value = rhs.getvalue();
    s << "(";
    if (value.has_value())
    {
        s << std::hex << std::setw(nibbles) << std::uppercase << std::setfill('0') << value.value();
    }
    else
    {
        for (auto i = 0u; i < nibbles; ++i)
        {
            s << "?";
        }
    }
    s << ")";

    s.flags(flags);
    return s;
}

#endif
