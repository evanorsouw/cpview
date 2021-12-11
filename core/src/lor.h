
#ifndef _LOR_H_
#define _LOR_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class lor : public component
	{
	public:
		lor(const lor& rhs) = default;

		lor(std::shared_ptr<system> sys, wire c1, wire c2) : lor(sys, "", { c1, c2 }) {}
		lor(std::shared_ptr<system> sys, std::string name, wire c1, wire c2) : lor(sys, name, { c1, c2 }) {}
		lor(std::shared_ptr<system> sys, wire c1, wire c2, wire c3) : lor(sys, "", { c1, c2, c3 }) {}
		lor(std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3) : lor(sys, name, { c1, c2, c3 }) {}
		lor(std::shared_ptr<system> sys, wire c1, wire c2, wire c3, wire c4) : lor(sys, "", { c1, c2, c3, c4 }) {}
		lor(std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3, wire c4) : lor(sys, name, { c1, c2, c3, c4 }) {}
		lor(std::shared_ptr<system> sys, int ninputs) : lor(sys, "", ninputs) {}

		lor(std::shared_ptr<system> sys, uint32_t ninputs) : component(sys, simtype::lor, "", 1, ninputs, 1) {}
		lor(std::shared_ptr<system> sys, std::string name, uint32_t ninputs) : component(sys, simtype::lor, name, 1, ninputs, 1) {}
		lor(std::shared_ptr<system> sys, std::initializer_list<wire> inputs) : component(sys, simtype::lor, "", 1, 0, 1) { addinputs(inputs); }
		lor(std::shared_ptr<system> sys, std::string name, std::initializer_list<wire> inputs) : component(sys, simtype::lor, name, 1, 0, 1) { addinputs(inputs); }
		lor(std::shared_ptr<system> sys, vector inputs) : component(sys, simtype::lor, "", 1, 0, 1) { addinputs(inputs); }
		lor(std::shared_ptr<system> sys, std::string name, vector inputs) : component(sys, simtype::lor, name, 1, 0, 1) { addinputs(inputs); }

		wire out() const { return *this; }

		wallclock process(const std::vector<wirestate>& cachedoutputs)
		{
			auto state = cachedoutputs[getinput(0).id()];
			for (auto i = 1u; i < getninputs(); i++)
			{
				state = state.ored(cachedoutputs[getinput(i).id()]);
			}
			return setwirestate(out(), state);
		}
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::lor& rhs)
{
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
