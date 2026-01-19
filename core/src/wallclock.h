
#ifndef _WALLCLOCK_H_
#define _WALLCLOCK_H_

#include <cstdint>
#include <iostream>
#include <limits>
#include <string>

namespace sim {

   /* @brief class that represents a moment in time. the interpretation
    * of its value is arbitrary, ticks, ns, us, sec.
    */
   class wallclock
   {
   private:
      long long _value;

   public:
      /* @brief construct a clock instance with a specific initial value
       * @value initial value
       */
      wallclock(long long value = 0) : _value(value) {}

      /* @brief copy constructor */
      wallclock(const wallclock& rhs) { _value = rhs._value; }

      /* @brief assign this instance with the value from another instance.*/
      wallclock& operator=(const wallclock& rhs) = default;

      /* @brief assign this instance with an explicit value.*/
      wallclock& operator=(long long value) { _value = value; return *this; }

      /* @return the maximum value that this clock instance can reach .*/
      static wallclock max() { return wallclock(std::numeric_limits<long long>::max()); }

      /* @return the numerical value of the clock .*/
      long long ticks() const { return _value; }

      /* @brief compare 2 clock instances
       * @return true when this instance is less than the other clock
       */
      bool operator<(const wallclock& rhs) const { return _value < rhs._value; }

      /* @brief compare 2 clock instances
       * @return true when this instance is less or equal than the other clock
       */
      bool operator<=(const wallclock& rhs) const { return _value <= rhs._value; }

      /* @brief compare 2 clock instances
       * @return true when this instance is greater than the other clock
       */
      bool operator>(const wallclock& rhs) const { return _value > rhs._value; }

      /* @brief compare 2 clock instances
       * @return true when this instance is greater or equal than the other clock
       */
      bool operator>=(const wallclock& rhs) const { return _value >= rhs._value; }

      /* @brief compare 2 clock instances
       * @return true when both clock instance are exactly equal
       */
      bool operator==(const wallclock& rhs) const { return _value == rhs._value; }

      /* @brief compare 2 clock instances
       * @return true when both clock instance are not equal
       */
      bool operator!=(const wallclock& rhs) const { return _value != rhs._value; }

      /* @return the difference value between 2 clocks */
      long long operator-(const wallclock& rhs) { return _value - rhs._value; }

      /* @brief create a new clock from the current clock and an extra value
       * @return a new clock instance
       */
      wallclock operator+(long long v) const { return wallclock(_value + v); }

      /* @brief create a new clock from the current clock and an extra value
       * @return a new clock instance
       */
      wallclock operator+(int v) const { return wallclock(_value + v); }

      /* @brief create a new clock from the current clock and an extra value
       * @return a new clock instance
       */
      wallclock operator+(uint32_t v) const { return wallclock(_value + v); }

      /* @brief add a value to the current clock
       * @return this
       */
      wallclock operator+=(long long v) { _value += v; return *this; }

      /* @brief add a value to the current clock
       * @return this
       */
      wallclock operator+=(int v) { _value += v; return *this; }

      /* @brief add a value to the current clock
       * @return this
       */
      wallclock operator+=(uint32_t v) { _value += v; return *this; }

      /* @return the clock value as string */
      std::string asstring() const { return std::to_string(_value); }
   };
}

inline std::ostream& operator <<(std::ostream& s, const sim::wallclock& rhs)
{
   s << rhs.asstring();
   return s;
}

#endif
