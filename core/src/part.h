
#ifndef _PART_H_
#define _PART_H_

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

	class part
	{
	private:
		std::shared_ptr<systemstate> _system;
		std::shared_ptr<componentstate> _state;

	protected:
		part(system sys, const std::string name);

		void verifySameSystem(const wire& rhs) const { system::verifySame(_system, rhs.systemstate()); }
		void verifySameSystem(const vector& rhs) const { system::verifySame(_system, rhs.getsystem().state()); }

	public:
		virtual ~part() {}

		/** Get the symbolic name for this part assigned during creation */
		const std::string& name() const { return _state->name; }

		/** @return the system associated with this component */
		system getsystem() const;
	};
}

#endif
