
#ifndef _INPUT_H_
#define _INPUT_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	class input : public component
	{
	public:
		input(const input& rhs) = default;

		input(system& sys) : input(sys, "") {}
		input(system& sys, const std::string &name) : input(sys, name, wirestate::undefined()) {}
		input(system& sys, wirestate initialvalue) : input(sys, "", initialvalue) {}
		input(system &sys, const std::string &name, wirestate initialvalue);

		input& operator=(wirestate rhs);

		wire q() const { return getoutput(0); }

		operator wire() const { return q(); }

	protected:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return[](systemstate* sys, const componentstate* comp)
			{};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::input& rhs)
{
	return std::cout << rhs.q();
}

#endif
