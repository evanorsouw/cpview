
#ifndef _CLOCKEDLATCH_H_
#define _CLOCKEDLATCH_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	/* @brief a latch memory element that takes over its inputs as outputs
	 * on a rising clock edge. A latch has a fixed size after
	 * construction.
	 */
	class clockedlatch : public component
	{
	public:
		/* @brief copy constructor */
		clockedlatch(const clockedlatch& rhs) = default;

		/* @brief construct instance for a system of given size.
		 * @param sys the system this device is part of
		 * @param n the number of bits in this latch
		 */
		clockedlatch(const system& sys, uint32_t n) : clockedlatch(sys, "", n) {}

		/* @brief construct instance for a system of given size.
		 * @param sys the system this device is part of
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param n the number of bits in this latch
		 */
		clockedlatch(const system& sys, const std::string& name, uint32_t n) : clockedlatch(name, n, sys.undefined()) {}

		/* @brief construct instance for a system of given size.
		 * @param n the number of bits in this latch
		 * @param clk the wire used as clock input
		 */
		clockedlatch(uint32_t n, const wire& clk) : clockedlatch("", n, clk) {}

		/* @brief construct instance for a system of given size.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param n the number of bits in this latch
		 * @param clk the wire used as clock input
		 */
		clockedlatch(const std::string& name, uint32_t n, const wire& clk) : clockedlatch(name, sim::vector(clk.getsystem(), n), clk) {}

		/* @brief construct instance from a vector.
		 * @param inputs the vector to use as input.
		 */
		clockedlatch(const vector& inputs) : clockedlatch("", inputs) {}

		/* @brief construct instance for a system of given size.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param inputs the vector to use as input.
		 */
		clockedlatch(const std::string& name, const vector& inputs) : clockedlatch(name, inputs, inputs.getsystem().undefined()) {}

		/* @brief construct instance for a system of given size.
		 * @param inputs the vector to use as input.
		 * @param clk the wire used as clock input
		 */
		clockedlatch(const vector& inputs, const wire& clk) : clockedlatch("", inputs, clk) {}

		/* @brief construct instance for a system of given size.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param inputs the vector to use as input.
		 * @param clk the wire used as clock input
		 */
		clockedlatch(const std::string& name, const vector& inputs, const wire& clk);

		/* @brief Assign a vector as inputs for this latch
		 * @param rhs the vevtor to use as inputs
		 */
		clockedlatch& operator =(const vector& rhs) { return setin(rhs); };

		/* @brief Assign a vector as inputs for this latch
		 * @param rhs the vector to use as inputs
		 */
		clockedlatch& setin(const vector& inputs) { setinputs(1, inputs); return *this; }

		/* @return the vector used as input */
		vector getin() const { return getinputvector(1, getnoutputs()); }

		/* @brief assign a wire used as clock
		 * @param enable the wire used as clock input
		 */
		clockedlatch& setclk(const wire& clk) { setinput(0, clk); return *this; }

		/* @return the wire used as enable input */
		wire getclock() const { return getinput(0); }

		/* @return the latched output vector. */
		vector q() const { return getoutputvector(0, getnoutputs()); }

		/* @return the output of this latch appended with another vector */
		vector append(const vector& rhs) { return q().append(rhs); }

		operator vector() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::clockedlatch& rhs)
{
	return s << rhs.q();
}

#endif
