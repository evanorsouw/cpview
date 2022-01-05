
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

	protected:
		component(
			system sys, simtype type, std::string name, uint32_t latency,
			uint32_t ninputs, uint32_t noutputs,
			std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process);

		std::shared_ptr<systemstate> getSystemAndThrowIfEmpty(vector vec)
		{
			if (vec.size() == 0)
				throw std::invalid_argument("cannot create gate with 0 inputs");
			return vec[0].systemstate();
		}

		void verifySameSystem(const wire& rhs) const { system::verifySame(_system, rhs.systemstate()); }
		void verifySameSystem(const wire& lhs, const wire& rhs) const { system::verifySame(lhs.systemstate(), rhs.systemstate()); }
		void verifySameSystem(const system& lhs, const system& rhs) const { system::verifySame(lhs.state(), rhs.state()); }

	public:
		virtual ~component() {}

		/** First output is the default output of the component */
		operator wire() const { return getoutput(0); }

		/** Set the latency of this component in clock cycles. 
		 * The effects of chaning inputs is only seen after latency clockticks.
		 */
		void setlatency(uint32_t latency) { _state->latency = latency; }

		/** Get the latency of this component in clock cycles */
		uint32_t getlatency() const { return _state->latency; }

		/** Get the symbolic name for this component assigned during creation */
		const std::string& name() const { return _state->name; }

		/** @return the number of inputs for this component */
		uint32_t getninputs() const { return (uint32_t)_state->inputs.size(); }

		/** @return the number of outputs for this component */
		uint32_t getnoutputs() const { return (uint32_t)_state->outputs.size(); }

		/** @return the system associated with this component */
		system getsystem() const;

	protected:
		void setinput(uint32_t idx, wire input);
		void setinputs(uint32_t firstidx, vector inputs);
		void addinputs(std::initializer_list<wire> inputs) { addinputs(vector(inputs)); }
		void addinputs(const vector& inputs);

		void setcompdata(void* data) { _state->data = data; }
		template <typename T> T* getcompdata() const { return (T*)(_state->data); }

		wire getinput(uint32_t idx) const { return wire(_system, _state->inputs[idx]); }
		vector getinputvector(uint32_t offset, uint32_t n) const;
		wire getoutput(uint32_t idx) const;
		vector getoutputvector(uint32_t offset, uint32_t n) const;
		wirestate getwirestate(wire wire) const;
		wallclock setwirestate(wire wire, wirestate state);

		virtual std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process() 
		{ 
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedwirestates)
			{
				return wallclock::max();
			};
		}
	};
}

#endif
