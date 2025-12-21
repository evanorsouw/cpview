
#ifndef _COMPONENT_H_
#define _COMPONENT_H_

#include <concepts>
#include <cstdint>
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include "componentstate.h" 
#include "wirestate.h"
#include "system.h"
#include "systemstate.h"
#include "vector.h"
#include "wire.h"

namespace sim
{
	class componentstate;
	class system;

	/* @brief base-class for any component. Defines the inputs and output
	 * of the components and its latency. The component will create entries 
	 * to connect input wires and create output wires for outputs.
	 * Latency determine the number of clock ticks that signals take to
	 * propagate from input to output.
	 * Some general additional information is also stored here as well custom 
	 * data needed for some components.
	 */
	class component
	{
	private:
		std::shared_ptr<systemstate> _system;
		std::shared_ptr<componentstate> _state;

	protected:
		/* @brief constructor
		 * @param sys the system this device is part of
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param latency the latency of this component in ticks
		 * @param ninputs the number of inputs for this component
		 * @param noutput the number of outputs for this component
		 * @is_clock indication that this is a clock components
		 * @process a lambda that is called to process this component
		 * to the next state
		 */
		component(
			const sim::system &sys, const std::string &name, uint32_t latency,
			uint32_t ninputs, uint32_t noutputs, bool is_clock,
			std::function<void(systemstate*, const componentstate*)> process);

		/* @brief helper method to check if a connector vector has a system */
		system getSystemAndThrowIfEmpty(const vector& vec)
		{
			if (vec.size() == 0)
				throw std::invalid_argument("cannot create gate with 0 inputs");
			return vec[0].getsystem();
		}

		/* @brief helper method to check if a wire is on the same system as we are. */
		void verifySameSystem(const wire& rhs) const { system::verifySame(_system, rhs.getsystem()); }

		/* @brief helper method to assert 2 wires is on the same system. */
		void verifySameSystem(const wire& lhs, const wire& rhs) const { system::verifySame(lhs.getsystem(), rhs.getsystem()); }

		/* @brief helper method to assert 2 systems are identical. */
		void verifySameSystem(const system& lhs, const system& rhs) const { system::verifySame(lhs.state(), rhs.state()); }

	public:
		virtual ~component() {}

		/** Set the latency of this component in clock cycles.
		 * The effects of changing inputs is only seen after latency clockticks.
		 */
		void setlatency(uint32_t latency)
		{
			auto min = 1u;// _state->type == simtype::input ? 0u : 1u;
			_state->latency = std::max(min, latency);
		}

		/** Get the latency of this component in clock cycles */
		uint32_t getlatency() const { return _state->latency; }

		/** Get the symbolic name for this component assigned during creation */
		const std::string& name() const { return _state->name; }

		/** @return the number of inputs for this component */
		uint32_t getninputs() const { return (uint32_t)_state->inputs.size(); }

		/** @return the number of outputs for this component */
		uint32_t getnoutputs() const { return (uint32_t)_state->outputs.size(); }

		/** @return the system associated with this component */
		system getsystem() const { return _system; }

		void setinput(uint32_t idx, const wire& input);
		void setinputs(const wire& w1) { setinputs(0, { w1 }); }
		void setinputs(const wire& w1, const wire& w2) { setinputs(0, { w1,w2 }); }
		void setinputs(const wire& w1, const wire& w2, const wire& w3) { setinputs(0, { w1,w2,w3 }); }
		void setinputs(const wire& w1, const wire& w2, const wire& w3, const wire& w4) { setinputs(0, { w1,w2,w3,w4 }); }
		void setinputs(const vector& inputs) { return setinputs(0, inputs); }
		wire getinput(uint32_t idx) const { return wire(_system, _state->inputs[idx]); }

	protected:
		void setinputs(uint32_t firstidx, const vector& inputs);
		void addinputs(const std::initializer_list<wire>& inputs) { addinputs(vector(inputs)); }
		void addinputs(const vector& inputs);

		void setcompdata(componentdata* data) { _state->data = data; }
		template <typename T>
		requires std::derived_from<T, componentdata>
		T* getcompdata() const { return (T*)(_state->data); }

		vector getinputvector(uint32_t offset, uint32_t n) const;
		wire getoutput(uint32_t idx) const;
		vector getoutputvector(uint32_t offset, uint32_t n) const;
		wirestate getwirestate(const wire& wire) const;
		void setwirestate(const wire& wire, wirestate state);
		void setwirestate(const wire& wire, wirestate state, uint32_t latency);

		virtual std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
			{};
		}
	};
}

#endif
