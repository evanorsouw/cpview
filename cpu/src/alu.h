
#ifndef _ALU_H_
#define _ALU_H_

#include <iostream>
#include <string>

#include "mux.h"
#include "part.h"
#include "system.h"
#include "vector.h"
#include "vectorconnector.h"
#include "wire.h"
#include "wireconnector.h"

namespace cpview
{
	/**
	  * Construct an ALU with the following behavior:
	  * func=0000 (L)   => out = L, carry=-
	  * func=0001 (R)   => out = R, carry=-
	  * func=0010 (AND) => out = L & R, carry=-
	  * func=0011 (OR)  => out = L | R, carry=-
	  * func=0100 (XOR) => out = L ^ R, carry=-
	  * func=0101 (NOT) => out = !L, carry=-
	  * func=0110 (ADC) => out = L+R+Cin, carry=<overflow>
	  * func=0111 (SBC) => out = L-R-Cin, carry=<overflow>
	  * func=1000 (RLC) => out = L[7]=L[6],L[6]=L[5]...L[1]=L[0],L[0]=Cin, Carry=L[7]
	  * func=1001 (RRC) => out = L[7]=Cin,L[6]=L[7]...L[1]=L[2],L[0]=L[1], Carry=L[0]
	  */
	class alu : public sim::part
	{
	private:
		sim::mux _out;
		sim::mux _cout;
		sim::mux _vout;
		sim::vectorconnector _left;
		sim::vectorconnector _right;
		sim::wireconnector _cin;

	public:
		alu(const alu& rhs) = default;
		alu(const sim::system &sys, uint32_t width) : alu(sys, "", width) {}
		alu(const sim::system &sys, const std::string &name, uint32_t width) : alu(name, sim::vector(sys, width), sim::vector(sys, width), sys.undefined(), sim::vector(sys, 4)) {}
		alu(const sim::vector &l, const sim::vector &r, const sim::wire &cin, const sim::vector &func) : alu("", l, r, cin, func) {}
		alu(const std::string &name, const sim::vector &l, const sim::vector &r, const sim::wire &cin, const sim::vector &func);

		alu& setl(const sim::vector& l);
		alu& setr(const sim::vector& r);
		alu& setcin(const sim::wire& cin);
		alu& setfunc(const sim::vector& func);

		sim::vector q() const { return _out; }
		sim::wire cout() const { return _cout[0]; }
	
		sim::wire vout() const { return _vout[0]; }

		operator sim::vector() const { return q(); }
	};
}

inline std::ostream& operator <<(std::ostream& s, const cpview::alu& rhs)
{
	s << rhs.name();
	return s;
}

#endif
