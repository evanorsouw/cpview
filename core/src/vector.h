
#ifndef _VECTOR_H_
#define _VECTOR_H_

#include <vector>

#include "wire.h"

namespace sim
{

    class vector
    {
    public:
        typedef typename std::vector<wire> vector_type;
        typedef typename vector_type::const_iterator const_iterator;

    private:
        std::vector<wire> _bits;

    public:
        const_iterator begin() const noexcept { return _bits.cbegin(); }
        const_iterator end() const noexcept { return _bits.cend(); }

        size_t size() const { return _bits.size(); }
        wire operator [](uint32_t idx) const { return _bits[idx]; }
    };

}

#endif
