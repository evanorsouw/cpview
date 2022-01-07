
#include "alu.h"
#include "adder.h"

sim::alu::alu(std::string name, vector a, vector b, wire cin, vector func)
	: part(a.getsystem(), name)
	, _out(a.getsystem(), a.size())
	, _cout(a.getsystem().low())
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
	auto adc = sim::adder(a, b, cin);
	auto rlc = a.append(cin);
	auto rrc = a.prepend(cin);

	_out = mux(func, {
		a,                   // 0000
		b,                   // 0001
		a & b,               // 0010
		a | b ,              // 0011
		a ^ b ,              // 0100
		!a,                  // 0101
		adc.q(),             // 0110
		vundef,              // 0111
		rlc.sub(1,a.size()), // 1000
		rrc.sub(0,a.size())  // 1001
		}).q();
	_cout = mux(func, { 
		_cout,               // 0000
		_cout,               // 0001
		_cout,               // 0010
		_cout,               // 0011
		_cout,               // 0100
		_cout,               // 0101
		adc.cout(),          // 0110
		wundef,              // 0111
		rlc[0],              // 1000
		rrc[a.size()]        // 1001
		}).q()[0];
}
