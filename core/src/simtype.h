
#ifndef _SIMTYPE_H_
#define _SIMTYPE_H_

namespace sim 
{
	enum class simtype
	{
		adder,
		input,
		low,
		high,
		floating,
		clock,
		dff,
		jkff,
		tff,
		lnot,
		land,
		lnand,
		lor ,
		lnor,
		lxor,
		lxnor,
		latch,
		clockedlatch,
		mux,
		bus,
		driver,
		memory,
		custom,
		ntypes
	};
}

#endif

