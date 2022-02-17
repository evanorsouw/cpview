
#include "land.h"
#include "lor.h"
#include "lnot.h"
#include "lxor.h"
#include "systemstate.h"
#include "wire.h"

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

sim::system sim::wire::getsystem() const
{
	return _systemstate;
}
