
#ifndef _VALUE_H_
#define _VALUE_H_

#include "core/wallclock.h"

namespace sim {

template<typename T>
class value 
{
private:
	class shareddata
	{
	public:
		shareddata() : value(iostate::low()) {}
		T value;
		wallclock tset;
	};
	std::shared_ptr<shareddata> _state;

public:
	value() : _state(std::make_shared<shareddata>())
	{ }

	explicit value(T value) : _state(std::make_shared<shareddata>())
	{
		_state->value = value;
	}
	virtual ~value() {}

	value(const value& rhs) = default;

	T get() const { return _state->value; }

	wallclock tset() const { return _state->tset; }

	void set(T value, const wallclock &when) 
	{ 
		_state->value = value; 
		_state->tset = when;
		_state->subject.onNext(value);
	}

};

template<typename T>
std::ostream& operator <<(std::ostream &s, const value<T> &rhs)
{
	s << rhs.get();
	return s;
}

}

#endif
