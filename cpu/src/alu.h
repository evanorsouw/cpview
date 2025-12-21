
#ifndef _ALU_H_
#define _ALU_H_

#include <iostream>
#include <string>

#include "mux.h"
#include "part.h"
#include "system.h"
#include "vector.h"
#include "wire.h"

namespace cpview
{
	/**
	  * Construct an ALU with the following behavior:
	  * func=0000 (A)   => out = A, carry=-
	  * func=0001 (B)   => out = B, carry=-
	  * func=0010 (AND) => out = A & B, carry=-
	  * func=0011 (OR)  => out = A | B, carry=-
	  * func=0100 (XOR) => out = A ^ B, carry=-
	  * func=0101 (NOT) => out = !A, carry=-
	  * func=0110 (ADC) => out = A+B+Cin, carry=<overflow>
	  * func=0111 (SBC) => out = A-B-Cin, carry=<overflow>
	  * func=1000 (RLC) => out = A[7]=A[6],A[6]=A[5]...A[1]=A[0],A[0]=Cin, Carry=A[7]
	  * func=1001 (RRC) => out = A[7]=Cin,A[6]=A[7]...A[1]=A[2],A[0]=A[1], Carry=A[0]
	  */
	class alu : public sim::part
	{
	private:
		sim::mux _out;
		sim::mux _cout;
		sim::mux _vout;

	public:
		alu(const alu& rhs) = default;
		alu(const sim::system &sys, uint32_t width) : alu(sys, "", width) {}
		alu(const sim::system &sys, const std::string &name, uint32_t width) : alu(name, sim::vector(sys, width), sim::vector(sys, width), sys.undefined(), sim::vector(sys, 4)) {}
		alu(const sim::vector &a, const sim::vector &b, const sim::wire &cin, const sim::vector &func) : alu("", a, b, cin, func) {}
		alu(const std::string &name, const sim::vector &a, const sim::vector &b, const sim::wire &cin, const sim::vector &func);

		alu& setfunc(const sim::vector &func);

		sim::vector q() const { return _out.q(); }
		sim::wire cout() const { return _cout.q()[0]; }
		sim::wire vout() const { return _vout.q()[0]; }
	};
}

inline std::ostream& operator <<(std::ostream& s, const cpview::alu& rhs)
{
	s << rhs.name();
	return s;
}

#endif
