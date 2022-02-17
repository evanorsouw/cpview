
#ifndef _ADDER_H_
#define _ADDER_H_

#include <iostream>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	/**
	  * Implements an n-bit adder with carry-in and carry-out support.
	  *
	  * internal component storage:
	  * inputs: (2n+1): carryin, vector-a[n-1:0], vector-b[n-1:0]
	  * outputs: (n+1): vector-q,carryout
	  */
	class adder : public component
	{
	public:
		adder(const adder& rhs) = default;
		adder(system& sys, uint32_t width) : adder(sys, "", width) {}
		adder(system& sys, const std::string& name, uint32_t width) : adder(name, vector(sys, width), vector(sys, width)) {}
		adder(const vector& a, const vector& b) : adder("", a, b) {}
		adder(const std::string& name, const vector& a, const vector& b) : adder(name, a, b, system(getSystemAndThrowIfEmpty(a)).low()) {}
		adder(const vector& a, const vector& b, const wire& carryin) : adder("", a, b, carryin) {}
		adder(const std::string& name, const vector& a, const vector& b, const wire& carryin);

		adder& setcin(const wire& cin) { setinput(0, cin);  return *this; }
		wire getcin() const { return getinput(0); }
		adder& seta(const vector& a) { setinputs(1, a);  return *this; }
		vector geta() const { return getinputvector(1, getnoutputs() - 1); }
		adder& setb(const vector& b) { setinputs(getnoutputs(), b);  return *this; }
		vector getb() const { return getinputvector(getnoutputs(), getnoutputs() - 1); }

		operator vector() const { return q(); }
		operator wire() const { return cout(); }

		vector q() const { return getoutputvector(0, getnoutputs() - 1); }
		wire cout() const { return getoutput(getnoutputs() - 1); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::adder& rhs)
{
	return s << rhs.q() << "," << rhs.cout();
}

#endif
