
#ifndef _AND_H_
#define _AND_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class and : public component
	{		
	public:
		and (const and& rhs) = default;

		and (std::shared_ptr<system> sys, wire c1, wire c2) : and (sys, "", { c1, c2 }) {}
		and (std::shared_ptr<system> sys, std::string name, wire c1, wire c2) : and(sys, name, { c1, c2 }) {}
		and (std::shared_ptr<system> sys, wire c1, wire c2, wire c3) : and (sys, "", { c1, c2, c3 }) {}
		and (std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3) : and (sys, name, { c1, c2, c3 }) {}
		and (std::shared_ptr<system> sys, wire c1, wire c2, wire c3, wire c4) : and (sys, "", { c1, c2, c3, c4 }) {}
		and (std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3, wire c4) : and (sys, name, { c1, c2, c3, c4 }) {}
		and (std::shared_ptr<system> sys, int ninputs) : and (sys, "", ninputs) {}

		and (std::shared_ptr<system> sys, std::string name, uint32_t ninputs) : component(sys, simtype::and, name, 0, ninputs, 1) {}
		and (std::shared_ptr<system> sys, std::string name, std::initializer_list<wire> inputs) : component(sys, simtype::and, "", 0, 0, 1) { addinputs(inputs); }
		and (std::shared_ptr<system> sys, std::string name, vector inputs) : component(sys, simtype::and, name, 0, 0, 1) { addinputs(inputs); }

		wire out() const { return *this; }

		wallclock process(const std::vector<wirestate>& cachedoutputs)
		{
			auto state = cachedoutputs[getinput(0).id()];
			for (int i = 1; i < getninputs(); i++)
			{
				state = state.anded(cachedoutputs[getinput(i).id()]);
			}
			return changeWireState(out(), state);
		}
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::and& rhs)
{
	std::cout << rhs.state(rhs.getoutput(0));
	return s;
}

#endif
