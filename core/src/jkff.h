
#ifndef _JKFF_H_
#define _JKFF_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	class jkff : public component
	{
	public:
		jkff(const jkff& rhs) = default;

		jkff(system& sys) : jkff(sys, "") {}
		jkff(system sys, const std::string &name) : jkff("", sys.undefined(), sys.undefined(), sys.undefined()) {}
		jkff(const wire &clk) : jkff("", clk) {}
		jkff(const std::string& name, const wire& clk) : jkff(name, clk, clk.getsystem().undefined(), clk.getsystem().undefined()) {}
		jkff(const wire& clk, const wire& j, const wire& k) : jkff("",
			clk, j, k) {}
		jkff(const std::string& name, const wire& clk, const wire& j, const wire& k);

		jkff& setclk(const wire& clk) { setinput(0, clk); return *this; }
		wire getclk() { return getinput(0); }
		jkff& setj(const wire& j) { setinput(1, j); return *this; }
		wire getj() { return getinput(1); }
		jkff& setk(const wire& k) { setinput(2, k); return *this; }
		wire getk() { return getinput(2); }

		wire q() const { return getoutput(0); }
		wire nq() const { return getoutput(1); }

		operator wire() const { return q(); }

	private:
		std::function<void(systemstate *, const componentstate *)> process();
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::jkff& rhs)
{
	s << rhs.q();
	return s;
}

#endif
