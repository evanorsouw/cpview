
#include "alu.h"
#include "adder.h"

using namespace sim;

cpview::alu::alu(const std::string &name, const sim::vector &a, const sim::vector &b, const sim::wire &cin, const sim::vector &func)
	: sim::part(a.getsystem(), "alu", name)
	, _out(a.getsystem(), 8, 4)
	, _cout(a.getsystem(), 1, 4)
	, _vout(a.getsystem(), 1, 4)
{
	verifySameSystem(b);
	verifySameSystem(cin);
	verifySameSystem(func);

	if (a.size() != b.size())
		throw std::invalid_argument("alu sizes for a='" + std::to_string(a.size()) + "' and b='" + std::to_string(b.size()) + "' must be equal");
	if (func.size() != 4)
		throw std::invalid_argument("func vector must have size 4");

	auto wundef = getsystem().undefined();
	auto wlow = getsystem().low();
	auto vundef = vector(getsystem(), a.size());
	auto adc = adder("ALUADC", a, b, cin);
	auto sbc = adder("ALUSBC", a, !b, !cin);
	auto rlc = a.prepend(cin);
	auto rrc = a.append(cin);

	_out = mux("alu", func, {
		a,                   // 0000
		b,                   // 0001
		a & b,               // 0010
		a | b ,              // 0011
		a ^ b ,              // 0100
		!a,                  // 0101
		adc.q(),             // 0110
		sbc.q(),             // 0111
		rlc.sub(0,a.size()), // 1000
		rrc.sub(1,a.size())  // 1001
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
		rlc[a.size()],       // 1000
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
