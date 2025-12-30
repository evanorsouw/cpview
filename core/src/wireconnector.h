
#ifndef _WIRECONNECTOR_H_
#define _WIRECONNECTOR_H_

#include "component.h"
#include "system.h"
#include "vector.h"
#include "wirestate.h"

namespace sim 
{
	/* @brief class that allows a wire to be connected to another
	 * wire that may not exist yet. When the input becomes connected
	 * the already attached wires will immediately take the state of 
	 * the input.
	 * A wireconnector is in essence a 1-bit bus with 0 or 1 input.
	 */
	class wireconnector : public gate
	{
	public:
		wireconnector(const wireconnector& rhs) = default;

		/* @brief construct a wireconnector instance for N bits.
		 * @param sys the clock system to use
		 * @param width the number of bits on this connector.
		 */
		wireconnector(const system &sys) : wireconnector(sys, "") {}

		/* @brief construct a wireconnector instance for N bits with a name.
		 * @param sys the clock system to use
		 * @param name the symbolic name of this instance for reporting purposes.
		 * @param width the number of bits on this connector.
		 */
		wireconnector(const system &sys, const std::string &name)
			: gate(sys.state(), name, 0, 1, 1, false, process()) { }

		/* @brief connect a source wire to this connector. Any previous source
		 * is disconnected.
		 * @param source the wire to connect
		 * @returns this
		 */
		wireconnector& connect(const wire& w) { setinput(0, w); return *this; }

		/* @brief convenience method to connect a wire as source */
		wireconnector& operator=(const wire& w) { connect(w); return *this; }

	private:
		std::function<void(systemstate*, const componentstate*)> process()
		{
			return [](systemstate* sys, const componentstate* comp)
				{
					auto newstable = sys->now + comp->latency + rand() % sys->fluctuation;
					sys->wirestates[comp->outputs[0]]
						.set(sys->wirestates[comp->inputs[0]].get(), newstable);
				};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::wireconnector& rhs)
{
	s << rhs.q().state();
	return s;
}

#endif

