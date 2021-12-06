
#ifndef _COMPONENTSTATE_H_
#define _COMPONENTSTATE_H_

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "simtype.h"
#include "vector.h"
#include "wallclock.h"
#include "wire.h"
#include "wirestate.h"

namespace sim
{
	class system;

	class componentstate
	{
	public:
		uint32_t id = -1;
		simtype type = simtype::custom;
		std::string name;
		uint32_t latency = 0;
		std::vector<uint32_t> inputs;
		std::vector<uint32_t> outputs;
		std::function<wallclock(const std::vector<wirestate>&)> process;
	};

}

#endif
