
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
			wallclock tget;
		};
		std::shared_ptr<shareddata> _state;

	public:
		timedwirestate(const timedwirestate& rhs) = default;
		explicit timedwirestate(const wirestate state) : _state(std::make_shared<shareddata>()) { _state->state = state; }
		timedwirestate() : _state(std::make_shared<shareddata>()) {}

		wirestate get() const { return _state->state; }
		wallclock tget() const { return _state->tget; }
		void set(const wirestate state, const wallclock& when)
		{
			_state->state = state;
			_state->tget = when;
		}
		void set(wirestate state)
		{
			_state->state = state;
		}
	};

}

#endif
