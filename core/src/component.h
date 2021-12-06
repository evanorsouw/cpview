
#ifndef _COMPONENT_H_
#define _COMPONENT_H_

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "componentstate.h" 
#include "wirestate.h"
#include "simtype.h"
#include "vector.h"
#include "wallclock.h"
#include "wire.h"

namespace sim
{
	class system;
	class componentstate;
	class system;

	class component
	{
	private:
		std::shared_ptr<system> _system;
		std::shared_ptr<componentstate> _state;
		uint32_t _id;

	protected:
		component(std::shared_ptr<system> sys, simtype type, std::string name, uint32_t latency, uint32_t ninputs, uint32_t noutputs);

	public:
		void addinputs(std::initializer_list<wire> inputs);
		void addinputs(const vector& inputs);

		operator wire() const { return getoutput(0); }

		size_t getninputs() const { return _state->inputs.size(); }
		wire getinput(uint32_t idx) const { return _state->inputs[idx]; }
		size_t getnoutputs() const { return _state->outputs.size(); }
		wire getoutput(uint32_t idx) const;
		wirestate state(wire wire) const;

		virtual wallclock process(const std::vector<wirestate>& cachedoutputs) { return wallclock::max(); }

	protected:
		wallclock changeWireState(wire wire, wirestate newstate);
	};

}

#endif
