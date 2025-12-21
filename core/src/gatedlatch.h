
#ifndef _GATEDLATCH_H_
#define _GATEDLATCH_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	/* @brief a latch memory element that takes over its inputs as outputs
	 * while the enable is high. When enable is low, the chnages in inputs 
	 * have no effect of the output. A latch has a fixed size after 
	 * construction. The latch can be reset (all bits cleared) by setting 
	 * the reset input high. Reset takes precedence over enable.
	 * Both enable and reset must be connected otherwise all outputs will
	 * be undefined.
	 */
	class gatedlatch : public component
	{
	public:
		/* @brief copy constructor */
		gatedlatch(const gatedlatch& rhs) = default;

		/* @brief construct instance for a system of given size.
		 * @param sys the system this device is part of
		 * @param n the number of bits in this latch
		 */
		gatedlatch(const system& sys, uint32_t n) : gatedlatch(sys, "", n) {}

		/* @brief construct instance for a system of given size.
		 * @param sys the system this device is part of
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param n the number of bits in this latch
		 */
		gatedlatch(const system& sys, const std::string& name, uint32_t n) : gatedlatch(name, n, sys.undefined(), sys.undefined()) {}

		/* @brief construct instance for a system of given size.
		 * @param n the number of bits in this latch
		 * @param enable the wire used as enable input
		 * @param reset the wire used as reset input
		 */
		gatedlatch(uint32_t n, const wire& enable, const wire& reset) : gatedlatch("", n, enable, reset) {}

		/* @brief construct instance for a system of given size.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param n the number of bits in this latch
		 * @param enable the wire used as enable input
		 * @param reset the wire used as reset input
		 */
		gatedlatch(const std::string& name, uint32_t n, const wire& enable, const wire& reset) : gatedlatch(name, sim::vector(enable.getsystem(), n), enable, reset) {}

		/* @brief construct instance from a vector.
		 * @param inputs the vector to use as input.
		 */
		gatedlatch(const vector& inputs) : gatedlatch("", inputs, inputs.getsystem().undefined(), inputs.getsystem().undefined()) {}

		/* @brief construct instance for a system of given size.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param inputs the vector to use as input.
		 */
		gatedlatch(const std::string& name, const vector& inputs) : gatedlatch(name, inputs, inputs.getsystem().undefined(), inputs.getsystem().undefined()) {}

		/* @brief construct instance for a system of given size.
		 * @param inputs the vector to use as input.
		 * @param enable the wire used as enable input
		 * @param reset the wire used as reset input
		 */
		gatedlatch(const vector& inputs, const wire& enable, const wire& reset) : gatedlatch("", inputs, enable, reset) {}

		/* @brief construct instance for a system of given size.
		 * @param name the symbolic name of this instance for reporting purposes
		 * @param inputs the vector to use as input.
		 * @param enable the wire used as enable input
		 * @param reset the wire used as reset input
		 */
		gatedlatch(const std::string& name, const vector& inputs, const wire& enable, const wire& reset);

		/* @brief Assign a vector as inputs for this latch
		 * @param rhs the vevtor to use as inputs
		 */
		gatedlatch& operator =(const vector& rhs) { return setin(rhs); }

		/* @brief Assign a vector as inputs for this latch
		 * @param rhs the vevtor to use as inputs
		 */
		gatedlatch& setin(const vector& inputs);

		/* @return the vector used as input */
		vector getin() const { return getinputvector(2, getnoutputs()); }

		/* @brief assign a wire used as enable
		 * @param enable the wire used as enable input
		 */
		gatedlatch& setenable(const wire& enable);

		/* @return the wire used as enable input */
		wire getenable() const { return getinput(0); }

		/* @brief assign a wire used as reset
		 * @param reset the wire used as reset input
		 */
		gatedlatch& setreset(const wire& reset);

		/* @return the wire used as reset input */
		wire getreset() const { return getinput(1); }

		/* @return the latched output vector. */
		vector q() const { return getoutputvector(0, getnoutputs()); }
		operator vector() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::gatedlatch& rhs)
{
	s << rhs.q();
	return s;
}

#endif
