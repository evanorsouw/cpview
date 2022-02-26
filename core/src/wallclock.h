
#ifndef _WALLCLOCK_H_
#define _WALLCLOCK_H_

#include <cstdint>
#include <iostream>
#include <string>

namespace sim {	

class wallclock
{
private:
	long long _value;

public:
	wallclock(long long value=0) : _value(value) {}
	wallclock(const wallclock& rhs) { _value = rhs._value; }
	wallclock& operator=(const wallclock& rhs) = default;
	wallclock& operator=(long long value) { _value = value; return *this; }
	static wallclock max() { return wallclock(std::numeric_limits<long long>::max()); }
	long long ticks() const { return _value; }
	bool operator<(const wallclock& rhs) const { return _value < rhs._value; }
	bool operator<=(const wallclock& rhs) const { return _value <= rhs._value; }
	bool operator>(const wallclock& rhs) const { return _value > rhs._value; }
	bool operator>=(const wallclock& rhs) const { return _value >= rhs._value; }
	bool operator==(const wallclock& rhs) const { return _value == rhs._value; }
	bool operator!=(const wallclock& rhs) const { return _value != rhs._value; }
	long long operator-(const wallclock& rhs) { return _value - rhs._value; }
	wallclock operator+(long long v) const { return wallclock(_value+v); }
	wallclock operator+(int v) const { return wallclock(_value + v); }
	wallclock operator+(uint32_t v) const { return wallclock(_value + v); }
	wallclock operator+=(long long v) { _value += v; return *this; }
	wallclock operator+=(int v) { _value += v; return *this; }
	wallclock operator+=(uint32_t v) { _value += v; return *this; }
	std::string asstring() const { return std::to_string(_value); }
};

inline std::ostream& operator <<(std::ostream& s, const wallclock& rhs)
{
	s << rhs.asstring();
	return s;
}

}

#endif
