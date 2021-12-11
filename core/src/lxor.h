
#ifndef _LXOR_H_
#define _LXOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class lxor : public component
	{
	public:
		lxor(const lxor& rhs) = default;

		lxor(std::shared_ptr<system> sys, wire c1, wire c2) : lxor(sys, "", { c1, c2 }) {}
		lxor(std::shared_ptr<system> sys, std::string name, wire c1, wire c2) : lxor(sys, name, { c1, c2 }) {}
		lxor(std::shared_ptr<system> sys, wire c1, wire c2, wire c3) : lxor(sys, "", { c1, c2, c3 }) {}
		lxor(std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3) : lxor(sys, name, { c1, c2, c3 }) {}
		lxor(std::shared_ptr<system> sys, wire c1, wire c2, wire c3, wire c4) : lxor(sys, "", { c1, c2, c3, c4 }) {}
		lxor(std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3, wire c4) : lxor(sys, name, { c1, c2, c3, c4 }) {}
		lxor(std::shared_ptr<system> sys, int ninputs) : lxor(sys, "", ninputs) {}

		lxor(std::shared_ptr<system> sys, uint32_t ninputs) : component(sys, simtype::lxor, "", 1, ninputs, 1) {}
		lxor(std::shared_ptr<system> sys, std::string name, uint32_t ninputs) : component(sys, simtype::lxor, name, 1, ninputs, 1) {}
		lxor(std::shared_ptr<system> sys, std::initializer_list<wire> inputs) : component(sys, simtype::lxor, "", 1, 0, 1) { addinputs(inputs); }
		lxor(std::shared_ptr<system> sys, std::string name, std::initializer_list<wire> inputs) : component(sys, simtype::lxor, name, 1, 0, 1) { addinputs(inputs); }
		lxor(std::shared_ptr<system> sys, vector inputs) : component(sys, simtype::lxor, "", 1, 0, 1) { addinputs(inputs); }
		lxor(std::shared_ptr<system> sys, std::string name, vector inputs) : component(sys, simtype::lxor, name, 1, 0, 1) { addinputs(inputs); }

		wire out() const { return *this; }

		wallclock process(const std::vector<wirestate>& cachedoutputs)
		{
			auto state = cachedoutputs[getinput(0).id()];
			for (auto i = 1u; i < getninputs(); i++)
			{
				state = state.xored(cachedoutputs[getinput(i).id()]);
			}
			return setwirestate(out(), state);
		}
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::lxor& rhs)
{
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
