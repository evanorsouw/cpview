
#ifndef _COMPONENTSTATE_H_
#define _COMPONENTSTATE_H_

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "componentdata.h"
#include "wire.h"

namespace sim
{
	class system;

	/* @brief class to capture the state of a component. 
	 * For most components this state is enough to store all information.
	 * Some components may need to store more or different state. These
	 * components can then use an additional componentdata instance.
	 */
	class componentstate
	{
	public:
		~componentstate() { delete data; }
	public:
		uint32_t id = -1;

		/* @brief indication that this component represents a clock */
		bool is_clock = false;

		/* @brief captures the symbolic name of this instance. */
		std::string name;

		std::string parttype; // when type=part

		/* @brief captures the latency of this component. Latency indicates how many 
		 * clock cycles are needed before changes on the input become visible at the 
		 * output. 
		 */
		uint32_t latency = 0;

		/* @brief contains the ids of the input wires for this component. */
		std::vector<uint32_t> inputs;

		/* @brief contains the ids of the output wires for this component. */
		std::vector<uint32_t> outputs;

		/* @brief the lambda that is called to do processing from inputs to outputs. */
		std::function<void(systemstate *sys, componentstate *comp)> process;

		/* @brief optional data */
		componentdata *data = 0;
	};

}

#endif
