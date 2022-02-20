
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

	class part
	{
	private:
		std::shared_ptr<systemstate> _system;
		std::shared_ptr<componentstate> _state;

	protected:
		/**
		 * \brief Create a custom part constructed from basic elements.
		 * \param sys the system this part belongs to.
		 * \param parttype the type of part e.g. '74181' if this part mimics a 74181 alu.
		 * \param name the instance name of this part e.g. 'alulow'
		 */
		part(const system &sys, const std::string &parttype, const std::string &name);

		void verifySameSystem(const wire& rhs) const { system::verifySame(_system, rhs.getsystem()); }
		void verifySameSystem(const vector& rhs) const { system::verifySame(_system, rhs.getsystem().state()); }

	public:
		virtual ~part() {}

		/** Get the symbolic name for this part */
		const std::string& parttype() const { return _state->parttype; }

		/** Get the symbolic name for this instance */
		const std::string& name() const { return _state->name; }

		/** @return the system associated with this component */
		system getsystem() const;
	};
}

#endif
