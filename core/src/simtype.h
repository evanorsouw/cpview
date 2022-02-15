
#ifndef _SIMTYPE_H_
#define _SIMTYPE_H_

namespace sim 
{
	enum class simtype
	{
		adder,
		bus,
		clock,
		clockedlatch,
		dff,
		driver,
		floating,
		high,
		input,
		jkff,
		land,
		latch,
		lnand,
		lnor,
		lnot,
		lor,
		low,
		lxor,
		lxnor,
		memory,
		mux,
		part,
		reset,
		tff,
		ntypes
	};
}

#endif

