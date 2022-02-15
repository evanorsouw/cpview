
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
			wirestate nextstate;
			wirestate state;
			wallclock whennext;
			bool hasnext;
		};
		std::shared_ptr<shareddata> _state;

	public:
		timedwirestate(const timedwirestate& rhs) = default;
		explicit timedwirestate(const wirestate state) : _state(std::make_shared<shareddata>()) { _state->state = _state->nextstate = state; }
		timedwirestate() : _state(std::make_shared<shareddata>()) {}

		wirestate get() const
		{
			return _state->state;
		}
		wallclock whennext() const
		{
			return _state->whennext;
		}
		void set(const wirestate& state, const wallclock& when)
		{
			if (state.transitionCleared() != _state->state.transitionCleared())
			{
				if (state.transitionCleared() != _state->nextstate.transitionCleared())
				{
					_state->nextstate = state;
					_state->whennext = when;
					_state->hasnext = true;
				}
			}
		}
		void set(wirestate state)
		{
			_state->state = _state->nextstate = state;
			_state->whennext = wallclock(0);
			_state->hasnext = true;
		}
		void cycle(wallclock now)
		{
			if (_state->hasnext && now >= _state->whennext)
			{
				_state->state = _state->nextstate;
				_state->hasnext = false;
			}
			else
			{
				_state->state.clearTransition();
			}
		}
	};

}

#endif
