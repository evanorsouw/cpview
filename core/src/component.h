
#ifndef _COMPONENT_H_
#define _COMPONENT_H_

#include <cstdint>
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include "componentstate.h" 
#include "wirestate.h"
#include "simtype.h"
#include "system.h"
#include "systemstate.h"
#include "vector.h"
#include "wire.h"

namespace sim
{
	class componentstate;
	class system;

	class component
	{
	private:
		std::shared_ptr<systemstate> _systemstate;
		std::shared_ptr<componentstate> _state;

	protected:
		component(
			const sim::system &sys, simtype type, const std::string &name, uint32_t latency,
			uint32_t ninputs, uint32_t noutputs,
			std::function<void(systemstate*, const componentstate*)> process);

		system getSystemAndThrowIfEmpty(const vector& vec)
		{
			if (vec.size() == 0)
				throw std::invalid_argument("cannot create gate with 0 inputs");
			return vec[0].getsystem();
		}

		void verifySameSystem(const wire& rhs) const { system::verifySame(_systemstate, rhs.getsystem()); }
		void verifySameSystem(const wire& lhs, const wire& rhs) const { system::verifySame(lhs.getsystem(), rhs.getsystem()); }
		void verifySameSystem(const system& lhs, const system& rhs) const { system::verifySame(lhs.state(), rhs.state()); }

	public:
		virtual ~component() {}

		/** Set the latency of this component in clock cycles.
		 * The effects of chaning inputs is only seen after latency clockticks.
		 */
		void setlatency(uint32_t latency)
		{
			auto min = _state->type == simtype::input ? 0u : 1u;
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
		system getsystem() const { return _systemstate; }

	protected:
		void setinput(uint32_t idx, const wire& input);
		void setinputs(uint32_t firstidx, const vector& inputs);
		void addinputs(const std::initializer_list<wire>& inputs) { addinputs(vector(inputs)); }
		void addinputs(const vector& inputs);

		void setcompdata(void* data) { _state->data = data; }
		template <typename T> T* getcompdata() const { return (T*)(_state->data); }

		wire getinput(uint32_t idx) const { return wire(_systemstate, _state->inputs[idx]); }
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
