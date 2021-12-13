
#ifndef _COMPONENT_H_
#define _COMPONENT_H_

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "componentstate.h" 
#include "wirestate.h"
#include "simtype.h"
#include "system.h"
#include "systemstate.h"
#include "vector.h"
#include "wallclock.h"
#include "wire.h"

namespace sim
{
	class componentstate;
	class system;

	class component
	{
	private:
		std::shared_ptr<systemstate> _system;
		std::shared_ptr<componentstate> _state;
		uint32_t _id;

	protected:
		component(system sys, simtype type, std::string name, uint32_t latency, uint32_t ninputs, uint32_t noutputs);

	public:
		void setinput(uint32_t idx, wire input);
		void addinputs(std::initializer_list<wire> inputs);
		void addinputs(const vector& inputs);

		/** First output is the default output of the component */
		operator wire() const { return getoutput(0); }

		system getsystem() const;

		void setlatency(uint32_t latency) { _state->latency = latency; }
		uint32_t getlatency() const { return _state->latency; }
		const std::string& name() const { return _state->name; }
		size_t getninputs() const { return _state->inputs.size(); }
		size_t getnoutputs() const { return _state->outputs.size(); }

		wire getinput(uint32_t idx) const { return wire(_system, _state->inputs[idx]); }
		wire getoutput(uint32_t idx) const;
		wirestate getwirestate(wire wire) const;
		wallclock setwirestate(wire wire, wirestate state);

		/** make 1 processing step for this components
		 * 
		 * @param cachedoutputs the collection of all wirestates at the time of the processing step.
		 * @returns the wallclock time that the outputs for this component have stabilized.
		 */
		virtual wallclock process(const std::vector<wirestate>& wirestates) { return wallclock::max(); }
	};
}

#endif
