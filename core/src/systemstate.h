
#ifndef _SYSTEMSTATE_H_
#define _SYSTEMSTATE_H_

#include <memory>
#include <vector>

#include "timedwirestate.h"
#include "wallclock.h"

namespace sim 
{
	class componentstate;

	/// <summary>
	/// Class representing the state 
	/// </summary>
	class systemstate
	{
	public:
		static const int id_low = 0;
		static const int id_high = 1;
		static const int id_undefined = 2;

	public:
		std::vector<std::shared_ptr<componentstate>> components;
		std::vector<timedwirestate> wirestates;
		wallclock now;
		uint32_t fluctuation = 1;
	};
}

#endif
