
#ifndef _SYSTEMSTATE_H_
#define _SYSTEMSTATE_H_

#include <memory>
#include <vector>

#include "componentstate.h"
#include "timedwirestate.h"
#include "wallclock.h"
#include "wirestate.h"

namespace sim 
{
	class systemstate
	{
	public:
		std::vector<std::shared_ptr<componentstate>> components;
		std::vector<timedwirestate> wirestates;
		std::vector<wirestate> cachedwirestates;
		wallclock now;
		uint32_t fluctuation = 1;
	};
}

#endif
