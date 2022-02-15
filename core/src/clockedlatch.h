
#ifndef _CLOCKEDLATCH_H_
#define _CLOCKEDLATCH_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	class clockedlatch : public component
	{
	public:
		clockedlatch(const clockedlatch& rhs) = default;
		clockedlatch(system sys, uint32_t n) : clockedlatch(sys, "", n) {}
		clockedlatch(system sys, const std::string name, uint32_t n) : clockedlatch(name, n, sys.undefined()) {}
		clockedlatch(uint32_t n, const wire clk) : clockedlatch("", n, clk) {}
		clockedlatch(const std::string name, uint32_t n, const wire clk) : clockedlatch(name, sim::vector(clk.systemstate(), n), clk) {}
		clockedlatch(const vector inputs) : clockedlatch("", inputs) {}
		clockedlatch(const std::string name, const vector inputs) : clockedlatch(name, inputs, inputs.getsystem().undefined()) {}
		clockedlatch(const vector inputs, const wire clk) : clockedlatch("", inputs, clk) {}
		clockedlatch(const std::string name, const vector inputs, const wire clk);

		clockedlatch &operator =(const vector& rhs) { return setin(rhs); };

		clockedlatch& setin(const vector &inputs) { setinputs(1, inputs); return *this; }
		vector getin() const { return getinputvector(1, getnoutputs()); }

		clockedlatch& setclock(const wire clk) { setinput(0, clk); return *this; }
		wire getclock() const { return getinput(0); }

		operator vector() const { return q(); }

		vector q() const { return getoutputvector(0, getnoutputs()); }

	private:
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::clockedlatch& rhs)
{
	return s << rhs.q();
}

#endif
