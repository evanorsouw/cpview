
#ifndef _PART_H_
#define _PART_H_

#include <memory>
#include <string>

#include "componentstate.h" 
#include "system.h"
#include "systemstate.h"
#include "vector.h"
#include "wire.h"

namespace sim
{
	class componentstate;

	/* @brief a part is similar to a component but instead of reserving
	 * inputs and allocating output, a part combines existing components
	 * into new functionality.
	 */
	class part
	{
	private:
		std::shared_ptr<systemstate> _system;
		std::shared_ptr<componentstate> _state;

	protected:
		/**
		 * @brief Create a custom part constructed from basic elements.
		 * @param sys the system this part belongs to.
		 * @param parttype the type of part e.g. '74181' if this part mimics a 74181 alu.
		 * @param name the instance name of this part e.g. 'alulow'
		 */
		part(const system& sys, const std::string& parttype, const std::string& name)
		{
			_system = sys.state();
			_state = std::make_shared<componentstate>();

			_state->process = [](systemstate* sys, const componentstate* comp) {};
			_state->name = name;
			_state->parttype = parttype;
			_state->latency = 1;
			sys.registercomponent(_state);
		}

		/* @brief helper method to check if a wire is on the same system as we are. */
		void verifySameSystem(const wire& rhs) const { system::verifySame(_system, rhs.getsystem()); }

		/* @brief helper method to check if a vector is on the same system as we are. */
		void verifySameSystem(const vector& rhs) const { system::verifySame(_system, rhs.getsystem().state()); }

		/* @brief convenience method returning an always-low wire. */
		wire low() const { return getsystem().low(); }

		/* @brief convenience method returning an always-high wire. */
		wire high() const { return getsystem().high(); }

		/* @brief convenience method returning a new wire. */
		wire createwire() const { return getsystem().createwire(); }

	public:
		virtual ~part() {}

		/** Get the symbolic name for this part */
		const std::string& parttype() const { return _state->parttype; }

		/** Get the symbolic name for this instance */
		const std::string& name() const { return _state->name; }

		/** @return the system associated with this component */
		system getsystem() const { return { _system }; }
	};
}

#endif
