
#ifndef _BUS_H_
#define _BUS_H_

#include <memory>
#include "component.h"
#include "simtype.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim {

	class bus : public component
	{
	public:
		bus(const bus& rhs) = default;
		bus(system sys, uint32_t width) : bus(sys, "", width) {}
		bus(system sys, const std::string name, uint32_t width) : component(sys, simtype::bus, name, 0, 0, width, process()) {}

		bus& connect(const vector source)
		{
			if (source.size() != getnoutputs())
				throw std::invalid_argument("vector width='" + std::to_string(source.size()) + "' does not match bus width='" + std::to_string(getnoutputs()) + "'");

			addinputs(source);
			return *this;
		}

		const sim::vector outputs() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return outputs(); }

		wire operator[](uint32_t idx) const
		{
			if (idx >= getnoutputs())
				throw std::invalid_argument("bus index out of range");
			return getoutput(idx);
		}

	private:
		std::function<wallclock(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>, const std::vector<wirestate>&)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp, const std::vector<wirestate>& cachedoutputs)
			{
				auto nextstable = sys->now + 1;
				if (comp->inputs.size() == 0)
					return nextstable;
				for (auto i = 0u; i < comp->outputs.size(); ++i)
				{
					auto nextstate = cachedoutputs[comp->inputs[i]];
					for (auto j = i + comp->outputs.size(); j < comp->inputs.size(); j += comp->outputs.size())
					{
						nextstate = nextstate.combine(cachedoutputs[comp->inputs[j]]);
					}
					sys->wirestates[comp->outputs[i]].set(nextstate, nextstable);
				}
				return nextstable;
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::bus& rhs)
{
	auto vec = rhs.outputs();
	for (auto i = 0u; i < vec.size(); ++i)
	{
		s << vec[i].state();
	}
	return s;
}

#endif

