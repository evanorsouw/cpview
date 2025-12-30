
#ifndef _VECTORCONNECTOR_H_
#define _VECTORCONNECTOR_H_

#include "component.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim 
{
	/* @brief class that allows a vector to be connected to another
	 * vector that may not exist yet. When the input becomes connected
	 * the already attached wires will immediately take the state of the input.
	 * A connector is in essence a bus with 0 or 1 input.
	 */
	class vectorconnector : public component
	{
	public:
		vectorconnector(const vectorconnector& rhs) = default;

		/* @brief construct a connector instance for N bits.
		 * @param sys the clock system to use
		 * @param width the number of bits on this connector.
		 */
		vectorconnector(const system &sys, uint32_t width) : vectorconnector(sys, "", width) {}

		/* @brief construct a connector instance for N bits with a name.
		 * @param sys the clock system to use
		 * @param name the symbolic name of this instance for reporting purposes.
		 * @param width the number of bits on this connector.
		 */
		vectorconnector(const system &sys, const std::string &name, uint32_t width)
			: component(sys.state(), name, 0, width, width, false, process()) { }

		/* @brief connect a source vector to this connector. Any previous source
		 * is disconnected.
		 * @param source the vector to connect
		 * @returns this
		 */
		vectorconnector& connect(const vector &source)
		{
			if (source.size() != getnoutputs())
				throw std::invalid_argument("source does not match connector size");
			setinputs(0, source);
			return *this;
		}

		/* @brief convenience method to connect a vector as source */
		vectorconnector& operator=(const vector& source) { connect(source); return *this; }

		/* @returns the output vector of this connector */
		vector q() const { return getoutputvector(0, getnoutputs()); }

		/* @brief cast-way of getting to the output */
		operator vector() const { return q(); }

		/* @param idx 0-based index of the wire of this bus to retrieve
		 * @returns the wire representing the combined state of the nth bit
		 */
		wire operator[](uint32_t idx) const
		{
			if (idx >= getnoutputs())
				throw std::invalid_argument("bus index out of range");
			return getoutput(idx);
		}

	private:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
				{
					auto newstable = sys->now + comp->latency + rand() % sys->fluctuation;
					for (auto i = 0u; i < comp->outputs.size(); ++i)
					{
						sys->wirestates[comp->outputs[i]]
							.set(sys->wirestates[comp->inputs[i]].get(), newstable);
					}
				};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::vectorconnector& rhs)
{
	s << rhs.q();
	return s;
}

#endif

