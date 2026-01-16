
#ifndef _WIRE_H_
#define _WIRE_H_

#include <cstdint>
#include <iomanip>
#include <memory>
#include <optional>
#include <vector>

#include "extensions.h"
#include "systemstate.h"
#include "uint128.h"
#include "wirestate.h"

namespace sim
{
    class vector;

    /* @brief Class representing a wire, or connection between an input and an output.
     * An output can have multiple wires connected to it.
     * An input has only 1 wire connected to it.
     */
    class wire
    {
        friend class system;
        friend class vector;
        friend class element;

    private:
        std::uint32_t _id;
        std::shared_ptr<systemstate> _systemstate;

        wire(std::shared_ptr<systemstate> sys) : _systemstate(sys), _id(_systemstate->createwire(wirestate::undefined())) {}
        wire(std::shared_ptr<systemstate>sys, std::uint32_t id) : _systemstate(sys), _id(id) {}

    public:
        wire(const wire& rhs) = default;

        /* @brief make this wire identical to another wire.
         * @param wire the wire to copy from.
         */
        wire& operator=(const wire& rhs) = default;

        /* @returns true when both wires refer to the same id, to compare their values, compare state() */
        bool operator==(const wire& rhs) const { return _id == rhs._id; }

        /* @returns the system used by this wire.*/
        system system() const;

        /* @return the id associated with this wire */
        std::uint32_t id() const { return _id; }

        /** @return the state of the wire */
        wirestate state() const { return _systemstate->getwirestate(_id); }

        /* @brief set state of the wire 
         * @param s the new state for this wire.
         * @return this for chaining.
         */
        wire &state(wirestate s) { _systemstate->setwirestate(_id, s); return *this; }

        wire q() const { return *this; }

        WIRE_EXTENSIONS_DECL()
    };
}

#include "system.h"
#include "vector.h"

inline sim::system sim::wire::system() const
{
    return sim::system(_systemstate);
}

WIRE_EXTENSIONS_IMPL(sim::wire)

#endif
