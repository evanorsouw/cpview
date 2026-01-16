
#include <digitalsim.h>
#include "alu.h"
#include "adder.h"
#include "extensions.h"

using namespace sim;

cpview::alu::alu(const std::string &name, const sim::vector &left, const sim::vector &right, const sim::wire &cin, const sim::vector &func)
	: part(left.system(), "alu", name)
	, _out(left.system(), 8, 4)
	, _cout(left.system(), 1, 4)
	, _vout(left.system(), 1, 4)
{
	verifySameSystem(right);
	verifySameSystem(cin);
	verifySameSystem(func);

	if (left.size() != right.size())
		throw std::invalid_argument("alu sizes for a='" + std::to_string(left.size()) + "' and b='" + std::to_string(right.size()) + "' must be equal");
	if (func.size() != 4)
		throw std::invalid_argument("func vector must have size 4");

	auto adc = adder("ALUADC", left, right, cin);
	auto sbc = adder("ALUSBC", left, !right, !cin);
	auto rlc = cin.append(left);
	auto rrc = left.append(cin);

	_out = mux("alu", func, {
		left,                   // 0000
		right,                  // 0001
		left & right,           // 0010
		left | right ,          // 0011
		left ^ right ,          // 0100
		!left,                  // 0101
		adc.q(),                // 0110
		sbc.q(),                // 0111
		rlc.sub(0,left.size()), // 1000
		rrc.sub(1,left.size())  // 1001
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
		rlc[left.size()],    // 1000
		rrc[0]               // 1001
		});
	_vout = mux("aluv", func, {
		low(),               // 0000
		low(),               // 0001
		low(),               // 0010
		low(),               // 0011
		low(),               // 0100
		low(),               // 0101
		adc.overflow(),      // 0110
		sbc.overflow(),      // 0111
		low(),               // 1000
		low()                // 1001
		});
}

cpview::alu& cpview::alu::setfunc(const sim::vector &func) 
{
	_out.setselector(func);
	_cout.setselector(func);
	return *this;
}
