
#include "clockenable.h"

sim::clockenable::clockenable(const std::string& name, const sim::wire& clk, const sim::wire& enable)
	: part(clk.getsystem(), "clockenable", name)
	, _q(clk.getsystem().createwire())
{
	sim::gatedlatch lat(vector(enable), sim::lnot(clk), getsystem().low());
	_q = sim::land(lat.q()[0], clk).q();
}
