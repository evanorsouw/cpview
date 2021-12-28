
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

		void setinput(uint32_t idx, wire input);
		void addinputs(std::initializer_list<wire> inputs) { addinputs(vector(inputs)); }
		void addinputs(const vector& inputs);

		/** First output is the default output of the component */
		operator wire() const { return getoutput(0); }

		system getsystem() const;

		void setlatency(uint32_t latency) { _state->latency = latency; }
		uint32_t getlatency() const { return _state->latency; }

		void setcompdata(void* data) { _state->data = data; }
		template <typename T> T* getcompdata() const { return (T*)(_state->data); }

		const std::string& name() const { return _state->name; }
		size_t getninputs() const { return _state->inputs.size(); }
		size_t getnoutputs() const { return _state->outputs.size(); }

		wire getinput(uint32_t idx) const { return wire(_system, _state->inputs[idx]); }
		vector getinputvector(uint32_t offset, uint32_t n) const;
		wire getoutput(uint32_t idx) const;
		vector getoutputvector(uint32_t offset, uint32_t n) const;
		wirestate getwirestate(wire wire) const;
		wallclock setwirestate(wire wire, wirestate state);
		wallclock setwirestate(wire wire, wirestate state, uint32_t latency);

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
