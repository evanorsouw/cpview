
#ifndef _IOSTATE_H_
#define _IOSTATE_H_

#include <iostream>

namespace sim {	

class iostate
{
private:
	uint32_t _state;

	static const uint32_t _stateMask = 0b00111;
	static const uint32_t _zero = 0b00001;
	static const uint32_t _one = 0b00010;
	static const uint32_t _short = 0b00011;
	static const uint32_t _open = 0b00000;
	static const uint32_t _undefined = 0b00100;
	static const uint32_t _active = 0b01000;
	static const uint32_t _transition = 0b10000;

private:
	iostate(uint32_t state) : _state(state) {}

public:
	iostate(bool state=false) { _state = state ? 0b0110 : 0b0101; }
	iostate(const iostate& rhs) : _state(rhs._state) {}

	operator uint32_t () { return _state; }

	iostate combine(const iostate& rhs) const 
	{
		if (isShort() || rhs.isShort())
			return shorted();
		if (isOpen())
			return rhs.transitionCleared();
		if (rhs.isOpen())
			return transitionCleared();
		if (isActive())
		{
			if (isLow())
			{
				if (rhs.isHigh())
					return shorted();
				return low();
			}
			if (rhs.isLow())
				return shorted();
			return high();
		}
		if (rhs.isActive())
			return rhs.transitionCleared();

		if (isHigh() != rhs.isHigh())
			return undefined();

		return rhs;
	}
	iostate transitionSet() const { return _state | _transition; }
	iostate transitionCleared() const { return _state & (~_transition); }
	iostate inverted() const {
		if (isLow())
			return high();
		if (isHigh())
			return low();
		return undefined();
	}
	iostate normal() const {
		if (isLow())
			return low();
		if (isHigh())
			return high();
		return undefined();
	}
	iostate anded(const iostate& rhs)
	{
		if (isUndefined() || rhs.isUndefined())
			return undefined();
		if (isLow() || rhs.isLow())
			return low();
		return high();
	}
	iostate ored(const iostate& rhs)
	{
		if (isUndefined() || rhs.isUndefined())
			return undefined();
		if (isHigh() || rhs.isHigh())
			return high();
		return low();
	}
	iostate xored(const iostate& rhs)
	{
		if (isHigh())
		{
			if (rhs.isLow())
				return high();
			if (rhs.isHigh())
				return low();
		}
		else if (isLow())
		{
			if (rhs.isLow())
				return low();
			if (rhs.isHigh())
				return high();
		}
		return undefined();
	}
	bool isUndefined() const { return !isLow() && !isHigh(); }
	bool isLow() const { return (_state & 0b0011) == 0b0001; }
	bool isHigh() const { return (_state & 0b0011) == 0b0010; }
	bool isShort() const { return (_state & 0b0011) == 0b0011; }
	bool isOpen() const { return (_state & 0b0011) == 0b0000; }
	bool isRising() const { return (_state & 0b1011) == 0b1010; }
	bool isFalling() const { return (_state & 0b1011) == 0b1001; }
	bool isActive() const { return (_state & _active ) == _active; }

	static iostate high() { return _one | _active; }
	static iostate low() { return _zero | _active; }
	static iostate undefined() { return _undefined; }
	static iostate shorted() { return _short | _active; }
	static iostate open() { return _open; }
};

inline std::ostream& operator <<(std::ostream& s, const iostate& rhs)
{
	if (rhs.isHigh())
		std::cout << "1";
	else if (rhs.isLow())
		std::cout << "0";
	else
		std::cout << "?";
	return s;
}

}

#endif
