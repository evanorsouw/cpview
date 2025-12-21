
#ifndef _JKFF_H_
#define _JKFF_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	/* @brief class that represents a JK-flipflop.
	 * https://en.wikipedia.org/wiki/Flip-flop_(electronics)
	 */
	class jkff : public component
	{
	public:
		/* @brief copy constructor */
		jkff(const jkff& rhs) = default;

		/* @brief construct instance for a system
		 * @param sys the system this device is part of
		 */
		jkff(system& sys) : jkff(sys, "") {}

		/* @brief construct an instance for a clock system with a name
		 * @param sys the system this device is part of
		 * @param name the symbolic name of this instance for reporting purposes
		 */
		jkff(system sys, const std::string &name) : jkff("", sys.undefined(), sys.undefined(), sys.undefined()) {}

		/* @brief construct an instance from a clock input
		 * @param clk the wire to use a clock signal
		 */
		jkff(const wire &clk) : jkff("", clk) {}

		/* @brief construct a named instance from a clock input
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param clk the wire to use a clock signal
		 */
		jkff(const std::string& name, const wire& clk) : jkff(name, clk, clk.getsystem().undefined(), clk.getsystem().undefined()) {}

		/* @brief construct a named instance from a clock input
		 * @param clk the wire to use a clock signal
		 * @param j the wire representing the J signal
		 * @param k the wire representing the K signal
		 */
		jkff(const wire& clk, const wire& j, const wire& k) : jkff("",
			clk, j, k) {}

		/* @brief construct a named instance from a clock input
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param clk the wire to use a clock signal
		 * @param j the wire representing the J signal
		 * @param k the wire representing the K signal
		 */
		jkff(const std::string& name, const wire& clk, const wire& j, const wire& k);

		/* @brief set the wire that is used as clock
		 * @param clk the wire to use a clock signal
		 */
		jkff& setclk(const wire& clk) { setinput(0, clk); return *this; }

		/* @return the wire used as clock signal */
		wire getclk() { return getinput(0); }

		/* @brief set the wire that is used as J input
		 * @param j the wire to use a J signal
		 */
		jkff& setj(const wire& j) { setinput(1, j); return *this; }

		/* @return the wire used as J signal */
		wire getj() { return getinput(1); }

		/* @brief set the wire that is used as K input
		 * @param k the wire to use a K signal
		 */
		jkff& setk(const wire& k) { setinput(2, k); return *this; }

		/* @return the wire used as K signal */
		wire getk() { return getinput(2); }

		/* @return the wire used as output */
		wire q() const { return getoutput(0); }

		/* @return the wire used as inverted output */
		wire nq() const { return getoutput(1); }

		operator wire() const { return q(); }

	private:
		std::function<void(systemstate *, const componentstate *)> process();
	};

}

inline std::ostream& operator <<(std::ostream& s, const sim::jkff& rhs)
{
	s << rhs.q();
	return s;
}

#endif
