
#include <sstream>
#include <regex>
#include <string>

#include "digitalsim.h"
#include "udecoder.h"
#include "ucode.h"

using namespace sim;
using namespace cpview;  

udecoder::udecoder(const sim::system& sys)
	: part(sys, "", "udecoder")
	, _condstore(sys)
	, _ucodeaddrstore(sys, "UCODEADDRSTORE", 8, UCODEADDRESSLINES)
	, _ucodestore(sys, "UCODESTORE", UCODEADDRESSLINES, ucode::ucodesize())
	, _uaddr(sys, UCODEADDRESSLINES)
	, _flags(sys, 8)
	, _databus(sys, 8)
	, _reset(sys)
	, _clk(sys)
	, _irq(sys)
	, _cachedirq(sys)
	, _addrsel(sys, 2)
    , _addrmux(sys, "ADDRMUX", UCODEADDRESSLINES, 2)
{
	_lastWrittenUcodeAddress = 0;

	_condstore.setflags(_flags);
	_condstore.setucondition(getUCodeVector("ucond"));

	sim::mux jmpmux("JMPMUX", _condstore.q(), 4);
	jmpmux.setin({
		sim::vector::fromLiteral(sys, 4, 1),
		getUCodeVector("ujmp") 
	});

	_cachedirq.setclk(_clk);
	auto clrirq = getUCodeWire("clrirq");
	_cachedirq.setd(!clrirq & (!_irq | _cachedirq.q()));

	auto load = getUCodeWire("load");
	auto flag_e = _flags[5];
	auto addrsel1 = (flag_e & _cachedirq & !clrirq) | !_reset;
	auto addrsel0 = load & !addrsel1;
	_addrsel = addrsel0.append(addrsel1);

	sim::mux hwvectormux("HWVECTORMUX", sim::vector(_reset),
		sim::vector::fromLiteral(sys, UCODEADDRESSLINES, 0),
		sim::vector::fromLiteral(sys, UCODEADDRESSLINES, 16));

	_addrmux.setsel(_addrsel);
	_addrmux.setin({
		adder("UADDR", _uaddr, jmpmux.q().signextend(UCODEADDRESSLINES)).q(),
		_ucodeaddrstore.q(),
		hwvectormux.q() 
	});

    _uaddr.setclk(_clk);
    _uaddr.setin(_addrmux);

	_ucodeaddrstore.setcs(low());
	_ucodeaddrstore.setoe(low());
	_ucodeaddrstore.setwe(high());
	_ucodeaddrstore.setaddress(_databus);
	_ucodestore.setcs(low());
	_ucodestore.setoe(low());
	_ucodestore.setwe(high());
	_ucodestore.setaddress(_uaddr);

}

sim::vector udecoder::getUCodeVector(const char *field) const
{
	auto def = ucode::getFieldDefinition(field);
	return _ucodestore.q().sub(def.offset, def.size);
}

sim::wire udecoder::getUCodeWire(const char* field) const
{
	auto def = ucode::getFieldDefinition(field);
	if (def.size != 1)
		throw new std::runtime_error(("cannot retrieve ucode field='" + std::string(field) + "' as wire").c_str());
	return _ucodestore.q()[def.offset];
}