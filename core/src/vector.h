
#ifndef _VECTOR_H_
#define _VECTOR_H_

#include <memory>
#include <vector>

#include "wire.h"

namespace sim
{
    class system;

    class vector
    {
    public:
        typedef typename std::vector<wire> vector_type;
        typedef typename vector_type::const_iterator const_iterator;

    private:
        std::vector<wire> _bits;

    public:
        vector(const sim::vector& rhs) = default;
        vector(std::shared_ptr<sim::system> sys, uint32_t n);
        vector(std::shared_ptr<sim::system> sys, wire i1, wire i2) : vector(sys, { i1,i2 }) {}
        vector(std::shared_ptr<sim::system> sys, wire i1, wire i2, wire i3) : vector(sys, { i1,i2,i3 }) {}
        vector(std::shared_ptr<sim::system> sys, wire i1, wire i2, wire i3, wire i4) : vector(sys, { i1,i2,i3,4 }) {}
        vector(std::shared_ptr<sim::system> sys, std::initializer_list<wire> inputs);

        const_iterator begin() const noexcept { return _bits.cbegin(); }
        const_iterator end() const noexcept { return _bits.cend(); }

        size_t size() const { return _bits.size(); }
        wire operator [](uint32_t idx) const { return _bits[idx]; }
    };
}

#endif
