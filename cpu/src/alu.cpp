
#include "alu.h"
#include "adder.h"

using namespace sim;

cpview::alu::alu(const std::string &name, const sim::vector &a, const sim::vector &b, const sim::wire &cin, const sim::vector &func)
	: sim::part(a.getsystem(), "alu", name)
	, _out(a.getsystem(), 8, 4)
	, _cout(a.getsystem(), 1, 4)
{
	verifySameSystem(b);
	verifySameSystem(cin);
	verifySameSystem(func);

	if (a.size() != b.size())
		throw std::invalid_argument("alu sizes for a='" + std::to_string(a.size()) + "' and b='" + std::to_string(b.size()) + "' must be equal");
	if (func.size() != 4)
		throw std::invalid_argument("func vector must have size 4");

	auto wundef = getsystem().undefined();
	auto vundef = vector(getsystem(), a.size());
	auto adc = adder("ALUADC", a, b, cin);
	auto rlc = a.append(cin);
	auto rrc = a.prepend(cin);

	_out = mux("alu", func, {
		a,                   // 0000
		b,                   // 0001
		a & b,               // 0010
		a | b ,              // 0011
		a ^ b ,              // 0100
		!a,                  // 0101
		adc.q(),             // 0110
		rlc.sub(1,a.size()), // 0111
		rrc.sub(0,a.size())  // 1000
		});
	_cout = mux("aluc", func, {
		getsystem().low(),   // 0000
		getsystem().low(),   // 0001
		_cout,               // 0010
		_cout,               // 0011
		_cout,               // 0100
		_cout,               // 0101
		adc.cout(),          // 0110
		rlc[0],              // 0111
		rrc[a.size()]        // 1000
		});
}

cpview::alu& cpview::alu::setfunc(const sim::vector &func) 
{
	_out.setsel(func);
	_cout.setsel(func);
	return *this;
}
