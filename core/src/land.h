
#ifndef _LAND_H_
#define _LAND_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class land : public component
	{
	public:
		land(const land& rhs) = default;

		land(std::shared_ptr<system> sys, wire c1, wire c2) : land(sys, "", { c1, c2 }) {}
		land(std::shared_ptr<system> sys, std::string name, wire c1, wire c2) : land(sys, name, { c1, c2 }) {}
		land(std::shared_ptr<system> sys, wire c1, wire c2, wire c3) : land(sys, "", { c1, c2, c3 }) {}
		land(std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3) : land(sys, name, { c1, c2, c3 }) {}
		land(std::shared_ptr<system> sys, wire c1, wire c2, wire c3, wire c4) : land(sys, "", { c1, c2, c3, c4 }) {}
		land(std::shared_ptr<system> sys, std::string name, wire c1, wire c2, wire c3, wire c4) : land(sys, name, { c1, c2, c3, c4 }) {}
		land(std::shared_ptr<system> sys, int ninputs) : land(sys, "", ninputs) {}

		land(std::shared_ptr<system> sys, uint32_t ninputs) : component(sys, simtype::land, "", 1, ninputs, 1) {}
		land(std::shared_ptr<system> sys, std::string name, uint32_t ninputs) : component(sys, simtype::land, name, 1, ninputs, 1) {}
		land(std::shared_ptr<system> sys, std::initializer_list<wire> inputs) : component(sys, simtype::land, "", 1, 0, 1) { addinputs(inputs); }
		land(std::shared_ptr<system> sys, std::string name, std::initializer_list<wire> inputs) : component(sys, simtype::land, name, 1, 0, 1) { addinputs(inputs); }
		land(std::shared_ptr<system> sys, vector inputs) : component(sys, simtype::land, "", 1, 0, 1) { addinputs(inputs); }
		land(std::shared_ptr<system> sys, std::string name, vector inputs) : component(sys, simtype::land, name, 1, 0, 1) { addinputs(inputs); }

		wire out() const { return *this; }

		wallclock process(const std::vector<wirestate>& cachedoutputs)
		{
			auto state = cachedoutputs[getinput(0).id()];
			for (auto i = 1u; i < getninputs(); i++)
			{
				state = state.anded(cachedoutputs[getinput(i).id()]);
			}
			return setwirestate(out(), state);
		}
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::land& rhs)
{
	std::cout << rhs.getwirestate(rhs.getoutput(0));
	return s;
}

#endif
