
#ifndef _DFF_H_
#define _DFF_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	class dff : public component
	{
	public:
		dff(const dff& rhs) = default;

		dff(const system& sys) : dff(sys, "") {}
		dff(const system sys, const std::string name) : dff(name, sys.undefined(), sys.undefined()) {}
		dff(const wire& clk) : dff("", clk) {}
		dff(const std::string& name, const wire& clk) : dff(name, clk, system(clk.getsystem()).undefined()) {}
		dff(const wire& clk, const wire& d) : dff("", clk, d) {}
		dff(const std::string &name, const wire &clk, const wire &d);

		dff& setclk(const wire& clk) { setinput(0, clk); return *this; }
		wire getclk() { return getinput(0); }
		dff& setd(const wire& d) { setinput(1, d); return *this; }
		wire getd() { return getinput(1); }

		wire q() const { return getoutput(0); }
		wire nq() const { return getoutput(1); }

		operator wire() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::dff& rhs)
{
	s << rhs.q();
	return s;
}

#endif
