
#include "alu.h"
#include "adder.h"

using namespace sim;

cpview::alu::alu(const std::string &name, const sim::vector &l, const sim::vector &r, const sim::wire &cin, const sim::vector &func)
	: sim::part(l.getsystem(), "alu", name)
	, _out(l.getsystem(), 8, 4)
	, _cout(l.getsystem(), 1, 4)
	, _vout(l.getsystem(), 1, 4)
{
	verifySameSystem(r);
	verifySameSystem(cin);
	verifySameSystem(func);

	if (l.size() != r.size())
		throw std::invalid_argument("alu sizes for a='" + std::to_string(l.size()) + "' and b='" + std::to_string(r.size()) + "' must be equal");
	if (func.size() != 4)
		throw std::invalid_argument("func vector must have size 4");

	auto wundef = getsystem().undefined();
	auto wlow = getsystem().low();
	auto vundef = vector(getsystem(), l.size());
	auto adc = adder("ALUADC", l, r, cin);
	auto sbc = adder("ALUSBC", l, !r, !cin);
	auto rlc = l.prepend(cin);
	auto rrc = l.append(cin);

	_out = mux("alu", func, {
		l,                   // 0000
		r,                   // 0001
		l & r,               // 0010
		l | r ,              // 0011
		l ^ r ,              // 0100
		!l,                  // 0101
		adc.q(),             // 0110
		sbc.q(),             // 0111
		rlc.sub(0,l.size()), // 1000
		rrc.sub(1,l.size())  // 1001
		});
	_cout = mux("aluc", func, {
		cin,                 // 0000
		cin,                 // 0001
		cin,                 // 0010
		cin,                 // 0011
		cin,                 // 0100
		cin,                 // 0101
		adc.cout(),          // 0110
		sbc.cout(),          // 0111
		rlc[l.size()],       // 1000
		rrc[0]               // 1001
		});
	_vout = mux("aluv", func, {
		wlow,                // 0000
		wlow,                // 0001
		wlow,                // 0010
		wlow,                // 0011
		wlow,                // 0100
		wlow,                // 0101
		adc.overflow(),      // 0110
		sbc.overflow(),      // 0111
		wlow,                // 1000
		wlow                 // 1001
		});
}

cpview::alu& cpview::alu::setfunc(const sim::vector &func) 
{
	_out.setsel(func);
	_cout.setsel(func);
	return *this;
}
