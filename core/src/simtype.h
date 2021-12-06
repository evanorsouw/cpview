
#ifndef _SIMTYPE_H_
#define _SIMTYPE_H_

namespace sim 
{
	enum class simtype
	{
		input,
		low,
		high,
		floating,
		clock,
		dff,
		jkff,
		tff,
		not,
		and,
		nand,
		or ,
		nor,
		xor,
		xnor,
		latch,
		clockedlatch,
		mux,
		bus,
		custom,
		ntypes
	};
}

#endif

