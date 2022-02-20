
#ifndef _COMPONENTSTATE_H_
#define _COMPONENTSTATE_H_

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "simtype.h"
#include "wire.h"

namespace sim
{
	class system;

	class componentstate
	{
	public:
		~componentstate() { delete data; }
	public:
		uint32_t id = -1;
		simtype type = simtype::part;
		std::string name;
		std::string parttype; // when type=part
		uint32_t latency = 0;
		std::vector<uint32_t> inputs;
		std::vector<uint32_t> outputs;
		std::function<void(systemstate *sys, componentstate *comp)> process;
		void *data = 0;
	};

}

#endif
