
#ifndef _ADDER_H_
#define _ADDER_H_

#include <iostream>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	/**
	  * @brief
	  * Implements an n-bit adder with carry-in and carry-out support and 
	  * provides an overflow indication when the input is signed.
	  *
	  * internal component storage:
	  * inputs: (2n+1): carryin, vector-a[n-1:0], vector-b[n-1:0]
	  * outputs: (n+2): vector-q,carryout,overflow
	  */
	class adder : public component
	{
	public:
		adder(const adder& rhs) = default;
		/* @brief Create an instance for an N bit adder.
		 * @param width the number of bits this adder can add.
		 */
		adder(const system& sys, uint32_t width) : adder(sys, "", width) {}

		/* @brief Create an instance for an N bit adder with a name.
		 * @param name the symbolic name of this instance for reporting.
		 * @param width the number of bits this adder can add.
		 */
		adder(const system& sys, const std::string& name, uint32_t width) : adder(name, vector(sys, width), vector(sys, width)) {}

		/* @brief Create an instance from 2 vectors. The vectors must be the same size 
		 * and from the same system.
		 * @param a the first vector
		 * @param b the second vector
		 */
		adder(const vector& a, const vector& b) : adder("", a, b) {}

		/* @brief Create an instance from 2 vectors with a name. 
		 * The vectors must be the same size and from the same system.
		 * @param name the symbolic name of this instance for reporting.
		 * @param a the first vector
		 * @param b the second vector
		 */
		adder(const std::string& name, const vector& a, const vector& b) : adder(name, a, b, system(getSystemAndThrowIfEmpty(a)).low()) {}

		/* @brief Create an instance from 2 vectors and a carry bit (typically 
		 * from a previous adder instance).
		 * The vectors must be the same size and from the same system.
		 * @param a the first vector
		 * @param b the second vector
		 * @param carryin the carry bit added to the total result.
		 */
		adder(const vector& a, const vector& b, const wire& carryin) : adder("", a, b, carryin) {}

		/* @brief Create an instance from 2 vectors and a carry bit (typically
		 * from a previous adder instance) with a name.
		 * The vectors must be the same size and from the same system.
		 * @param name the symbolic name of this instance for reporting.
		 * @param a the first vector
		 * @param b the second vector
		 * @param carryin the carry bit added to the total result.
		 */
		adder(const std::string& name, const vector& a, const vector& b, const wire& carryin);

		adder& setcin(const wire& cin) { setinput(0, cin);  return *this; }
		wire getcin() const { return getinput(0); }
		adder& seta(const vector& a) { setinputs(1, a);  return *this; }
		vector geta() const { return getinputvector(1, getnoutputs() - 2); }
		adder& setb(const vector& b) { setinputs(1 + getnoutputs() - 2, b);  return *this; }
		vector getb() const { return getinputvector(1 + getnoutputs() - 2, getnoutputs() - 2); }

		operator vector() const { return q(); }
		operator wire() const { return cout(); }

		vector q() const { return getoutputvector(0, getnoutputs() - 2); }
		wire cout() const { return getoutput(getnoutputs() - 2); }
		wire overflow() const { return getoutput(getnoutputs() - 1);  }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::adder& rhs)
{
	return s << rhs.q() << "," << rhs.cout();
}

#endif
