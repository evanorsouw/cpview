
#ifndef _TIMEDWIRESTATE_H_
#define _TIMEDWIRESTATE_H_

#include <cstdint>
#include <iostream>

#include "wirestate.h"
#include "wallclock.h"

namespace sim
{
   /* @brief wrapper for the wirestate class that adds a delay to mimic latency */
   class timedwirestate
   {
   private:
      class shareddata
      {
      public:
         shareddata() : state(wirestate::low()), hasnext(false) {}
         wirestate nextstate;
         wirestate state;
         wallclock whennext;
         bool hasnext;
      };
      std::shared_ptr<shareddata> _state;

   public:
      timedwirestate(const timedwirestate& rhs) = default;
      timedwirestate(const wirestate& state);
      timedwirestate();

      /* @return the wirestate for this instance */
      wirestate get() const;

      /* @return the time when this wirestate returns its new stable state */
      wallclock whennext() const;

      /* @brief sets the newstate and the time when this becomes value.
       * Retrieving the state before when will return the previous state.
       * Constantly setting the wirestate before the previous when is
       * reached will effectively never change the wirestate.
       * @param state new new state of the wire
       * @param when the moment in time that state becomes visible. Up to
       * then the old state remains visible.
       */
      void set(const wirestate& state, const wallclock& when);

      /* @brief set the wirestate unconditionally and instantly
       * @param state new new state of the wire
       */
      void set(wirestate state);

      /* @brief allow the wire to change its state based on current time.
       * @param now the current time
       */
      void updateForTime(wallclock now);
   };
}


inline sim::timedwirestate::timedwirestate(const wirestate& state)
   : _state(std::make_shared<shareddata>())
{
   _state->state = _state->nextstate = state;
}

inline sim::timedwirestate::timedwirestate()
   : _state(std::make_shared<shareddata>())
{
}

inline sim::wirestate sim::timedwirestate::get() const
{
   return _state->state;
}

inline sim::wallclock sim::timedwirestate::whennext() const
{
   return _state->whennext;
}

inline void sim::timedwirestate::set(const wirestate& state, const wallclock& when)
{
   if (state.transitionCleared() == _state->nextstate.transitionCleared())
      return;
   _state->nextstate = state;
   _state->whennext = when;
   _state->hasnext = true;
}

inline void sim::timedwirestate::set(wirestate state)
{
   _state->state = _state->nextstate = state;
   _state->whennext = wallclock(0);
   _state->hasnext = true;
}

inline void sim::timedwirestate::updateForTime(wallclock now)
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

#endif
