
#include "land.h"
#include "lor.h"
#include "lnot.h"
#include "lxor.h"
#include "systemstate.h"
#include "wire.h"

sim::wire::wire(const system& sys)
	: wire(sys, systemstate::id_undefined)
{
}

sim::wire::wire(const system & sys, uint32_t id)
	: _systemstate(sys.state()), _id(id)
{
}

sim::wire sim::wire::operator &(const sim::wire& rhs) const
{
	return sim::land(*this, rhs);
}

sim::wire sim::wire::operator |(const sim::wire& rhs) const
{
	return sim::lor(*this, rhs);
}

sim::wire sim::wire::operator ^(const sim::wire& rhs) const
{
	return sim::lxor(*this, rhs);
}

sim::wire sim::wire::operator !() const
{
	return sim::lnot(*this);
}

sim::wirestate sim::wire::state() const
{
	return _systemstate->wirestates[_id].get();
}

sim::wire &sim::wire::state(sim::wirestate s)
{
	_systemstate->wirestates[_id].set(s);
	return *this;
}

sim::vector sim::wire::append(const sim::wire& msb) const
{ 
	return sim::vector(msb, *this);
}

sim::vector sim::wire::append(const sim::vector& msb) const 
{ 
	return msb.prepend(*this); 
}

sim::system sim::wire::getsystem() const
{
	return _systemstate;
}
