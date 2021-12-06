
#ifndef _timedwirestate_H_
#define _timedwirestate_H_

#include <cstdint>
#include <iostream>

#include "wirestate.h"
#include "wallclock.h"

namespace sim
{

	class timedwirestate
	{
	private:
		class shareddata
		{
		public:
			shareddata() : state(wirestate::low()) {}
			wirestate state;
			wallclock tset;
		};
		std::shared_ptr<shareddata> _state;

	public:
		timedwirestate(const timedwirestate& rhs) = default;
		explicit timedwirestate(wirestate state) : _state(std::make_shared<shareddata>()) { _state->state = state; }
		timedwirestate() : _state(std::make_shared<shareddata>()) {}

		wirestate get() const { return _state->state; }
		wallclock tset() const { return _state->tset; }
		void set(wirestate state, const wallclock& when)
		{
			_state->state = state;
			_state->tset = when;
		}
	};

}

#endif
