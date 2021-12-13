
#include "land.h"
#include "lor.h"
#include "lnot.h"
#include "lxor.h"
#include "systemstate.h"
#include "wire.h"

sim::wire sim::wire::operator &(const sim::wire& rhs) const
{
	return sim::land(_system, *this, rhs);
}

sim::wire sim::wire::operator |(const sim::wire& rhs) const
{
	return sim::lor(_system, *this, rhs);
}

sim::wire sim::wire::operator ^(const sim::wire& rhs) const
{
	return sim::lxor(_system, *this, rhs);
}

sim::wire sim::wire::operator !() const
{
	return sim::lnot(_system, *this);
}

sim::wirestate sim::wire::state() const 
{ 
	return _system->cachedwirestates[_id]; 
}
