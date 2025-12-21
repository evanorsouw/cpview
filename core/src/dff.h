
#ifndef _DFF_H_
#define _DFF_H_

#include <memory>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	/* @brief class that represents a D-flipflop.
	 * https://en.wikipedia.org/wiki/Flip-flop_(electronics)
	 */
	class dff : public component
	{
	public:
		/* @brief copy constructor */
		dff(const dff& rhs) = default;

		/* @brief construct instance for a system
		 * @param sys the system this device is part of
		 */
		dff(const system& sys) : dff(sys, "") {}

		/* @brief construct an instance for a clock system with a name
		 * @param sys the system this device is part of
		 * @param name the symbolic name of this instance for reporting purposes
		 */
		dff(const system sys, const std::string name) : dff(name, sys.undefined(), sys.undefined()) {}

		/* @brief construct an instance from a clock input
		 * @param clk the wire to use a clock signal
		 */
		dff(const wire& clk) : dff("", clk) {}

		/* @brief construct a named instance from a clock input
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param clk the wire to use a clock signal
		 */
		dff(const std::string& name, const wire& clk) : dff(name, clk, system(clk.getsystem()).undefined()) {}

		/* @brief construct a named instance from a clock input
		 * @param clk the wire to use a clock signal
		 * @param d the wire representing the D signal
		 */
		dff(const wire& clk, const wire& d) : dff("", clk, d) {}

		/* @brief construct a named instance from a clock input
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param clk the wire to use a clock signal
		 * @param d the wire representing the D signal
		 */
		dff(const std::string &name, const wire &clk, const wire &d);

		/* @brief set the wire that is used as clock
		 * @param clk the wire to use a clock signal
		 */
		dff& setclk(const wire& clk) { setinput(0, clk); return *this; }

		/* @return the wire used as clock signal */
		wire getclk() { return getinput(0); }

		/* @brief set the wire that is used as T input
		 * @param t the wire to use a T signal
		 */
		dff& setd(const wire& d) { setinput(1, d); return *this; }

		/* @return the wire used as T input */
		wire getd() { return getinput(1); }

		/* @return the wire used as output */
		wire q() const { return getoutput(0); }

		/* @return the wire used as inverted output */
		wire nq() const { return getoutput(1); }

		operator wire() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::dff& rhs)
{
	s << rhs.q();
	return s;
}

#endif
