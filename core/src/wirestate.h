
#ifndef _WIRESTATE_H_
#define _WIRESTATE_H_

#include <cstdint>
#include <iostream>

namespace sim
{
   /* @brief captures the logic state of a wire; logic-0, logic-1, open, shorted
    * combined with active, passive and a transition indicator.
    */
   class wirestate
   {
   private:
      std::uint32_t _state;

      static const std::uint32_t _stateMask = 0b00111;
      static const std::uint32_t _zero = 0b00001;
      static const std::uint32_t _one = 0b00010;
      static const std::uint32_t _short = 0b00011;
      static const std::uint32_t _open = 0b00000;
      static const std::uint32_t _undefined = 0b00100;
      static const std::uint32_t _active = 0b01000;
      static const std::uint32_t _transition = 0b10000;

   private:
      explicit wirestate(std::uint32_t state) : _state(state) {}

   public:
      explicit wirestate(bool state = false) { _state = state ? high() : low(); }
      wirestate(const wirestate& rhs) : _state(rhs._state) {}

      operator std::uint32_t() { return _state; }
      bool operator ==(const wirestate& rhs) const { return _state == rhs._state; }
      bool operator !=(const wirestate& rhs) const { return _state != rhs._state; }

      /**
       * @brief Assign a new value to this instance.
       * If both logic states are either high or low and they differ then the transition flag is set.
       *
       * @param rhs the value to assign to this instance.
       * @return this
       */
      wirestate& operator=(const wirestate& rhs)
      {
         if ((isLogicHigh() && rhs.isLogicLow()) || (isLogicLow() && rhs.isLogicHigh())) {
            _state = rhs._state | _transition;
         }
         else {
            _state = rhs._state & (~_transition);
         }
         return *this;
      }

      wirestate operator &(const wirestate& rhs) const { return anded(rhs); }
      wirestate operator |(const wirestate& rhs) const { return ored(rhs); }
      wirestate operator ^(const wirestate& rhs) const { return xored(rhs); }

      /**
       * returns a comparable logicstate removed from active/passive or transition flags.
       * The value is used for logic comparisons.
       * @return 0 for low, 1 for high and -1 for undefined.
       */
      int logicstate() const { return isLogicLow() ? 0 : (isLogicHigh() ? 1 : -1); }

      /**
       * Clear the transition indicator on this instance.
       * @return this
       */
      wirestate& clearTransition() { _state &= ~_transition; return *this; }

      /**
       * Create a new state based on the electrical combination of 2 other wirestate.
       * This combined state is determined in the following order:
       * - if either is undefined: undefined
       * - if either is shorted: shorted
       * - is either is open: return the other
       * - if both are active and their state is not the same: shorted
       * - if both are active and their state is the same: the active state
       * - if both are passive and their state is not the same: undefined
       * - if both are passive and their state is the same: the passive state
       * @return this
       */
      wirestate combine(const wirestate& rhs) const
      {
         if (isUndefined() || rhs.isUndefined())
            return undefined();
         if (isShort() || rhs.isShort())
            return shorted();
         if (isOpen())
            return rhs.transitionCleared();
         if (rhs.isOpen())
            return transitionCleared();
         if (isActive())
         {
            if (!rhs.isActive())
               return *this;
            if (isLogicLow())
               return rhs.isLogicLow() ? low() : shorted();
            return rhs.isLogicHigh() ? high() : shorted();
         }
         if (rhs.isActive())
            return rhs.transitionCleared();

         if (isLogicHigh() != rhs.isLogicHigh())
            return undefined();

         return rhs;
      }

      wirestate transitionSet() const { return wirestate(_state | _transition); }
      wirestate transitionCleared() const { return wirestate(_state & (~_transition)); }

      /** @return the active or passive Inverted version of a input state, where an undefined input results in an undefined output. */
      wirestate inverted(bool active = true) const {
         if (isLogicLow())
            return high(active);
         if (isLogicHigh())
            return low(active);
         return undefined(active);
      }

      /** @return the active or passive version of a state */
      wirestate normal(bool active = true) const {
         if (isLogicLow())
            return low(active);
         if (isLogicHigh())
            return high(active);
         return undefined(active);
      }

      /** @return the active or passive AND of 2 given states, where any undefined input results in an undefined output. */
      wirestate anded(const wirestate& rhs, bool active = true) const
      {
         if (isLogicLow() || rhs.isLogicLow())
            return low(active);
         if (isLogicUndefined() || rhs.isLogicUndefined())
            return undefined(active);
         return high(active);
      }

      /** @return the active or passive OR of 2 given states, where any undefined input results in an undefined output. */
      wirestate ored(const wirestate& rhs, bool active = true) const
      {
         if (isLogicHigh() || rhs.isLogicHigh())
            return high(active);
         if (isLogicUndefined() || rhs.isLogicUndefined())
            return undefined(active);
         return low(active);
      }

      /** @return the active or passive XOR of 2 given states, where any undefined input results in an undefined output. */
      wirestate xored(const wirestate& rhs, bool active = true) const
      {
         if (isLogicHigh())
         {
            if (rhs.isLogicLow())
               return high(active);
            if (rhs.isLogicHigh())
               return low(active);
         }
         else if (isLogicLow())
         {
            if (rhs.isLogicLow())
               return low(active);
            if (rhs.isLogicHigh())
               return high(active);
         }
         return undefined(active);
      }

      /** @return true is this instance does not have a defined high or low state */
      bool isLogicUndefined() const { return !isLogicLow() && !isLogicHigh(); }

      /** @return true is this instance has a defined low state */
      bool isLogicLow() const { return (_state & _stateMask) == _zero; }

      /** @return true is this instance has a defined high state */
      bool isLogicHigh() const { return (_state & _stateMask) == _one; }

      /** @return true is this instance is explicitly defined as undefined */
      bool isUndefined() const { return (_state & _stateMask) == _undefined; }

      /** @return true is this instance has a shorted output state (2 opposite actives combined) */
      bool isShort() const { return (_state & _stateMask) == _short; }

      /** @return true is this instance has an open output state */
      bool isOpen() const { return (_state & _stateMask) == _open; }

      /** @return true if the last change to this instance was from low to high */
      bool isRising() const { return (_state & (_transition | _stateMask)) == (_transition | _one); }

      /** @return true if the last change to this instance was from high to low */
      bool isFalling() const { return (_state & (_transition | _stateMask)) == (_transition | _zero); }

      /** @return true if the output if this instance is active */
      bool isActive() const { return (_state & _active) == _active; }

      /** @returns an active or passive high state */
      static wirestate logicstate(int logicState, bool active = true) { return wirestate((logicState == 0 ? _zero : (logicState == 1 ? _one : _undefined)) | (active ? _active : 0)); }

      /** @returns an active or passive high state */
      static wirestate high(bool active = true) { return wirestate(_one | (active ? _active : 0)); }

      /** @returns an active or passive low state */
      static wirestate low(bool active = true) { return wirestate(_zero | (active ? _active : 0)); }

      /** @returns an active or passive undefined state (e.g. and(shorted,high) */
      static wirestate undefined(bool active = true) { return wirestate(_undefined | (active ? _active : 0)); }

      /** @returns an active shorted state (e.g. 2 opposite active combined) */
      static wirestate shorted() { return wirestate(_short | _active); }

      /** @returns an open state wire without any active or passive connections */
      static wirestate open() { return wirestate(_open); }
   };
}

inline std::ostream& operator <<(std::ostream& s, const sim::wirestate& rhs)
{
   if (rhs.isLogicHigh())
      s << "1";
   else if (rhs.isLogicLow())
      s << "0";
   else if (rhs.isShort())
      s << "x";
   else if (rhs.isOpen())
      s << "-";
   else
      s << "?";
   return s;
}

#endif
