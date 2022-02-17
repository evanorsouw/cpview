
#ifndef _BUS_H_
#define _BUS_H_

#include "component.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim {

	class bus : public component
	{
	public:
		bus(const bus& rhs) = default;
		bus(system &sys, uint32_t width) : bus(sys, "", width) {}
		bus(system &sys, const std::string &name, uint32_t width);

		bus& connect(const vector &source);

		const vector outputs() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return outputs(); }

		wire operator[](uint32_t idx) const;

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::bus& rhs)
{
	auto vec = rhs.outputs();
	for (const auto& i : vec)
	{
		s << i.state();
	}
	return s;
}

#endif

