
#ifndef _COMPONENTSTATE_H_
#define _COMPONENTSTATE_H_

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "simtype.h"
#include "wallclock.h"
#include "wire.h"
#include "wirestate.h"

namespace sim
{
	class system;

	class componentstate
	{
	public:
		~componentstate() { delete data; }
	public:
		uint32_t id = -1;
		simtype type = simtype::custom;
		std::string name;
		uint32_t latency = 0;
		std::vector<uint32_t> inputs;
		std::vector<uint32_t> outputs;
		std::function<wallclock(std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)> process;
		void *data = 0;
	};

}

#endif
