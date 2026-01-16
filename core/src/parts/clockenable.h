
#ifndef _CLOCKENABLE_H_
#define _CLOCKENABLE_H_

#include <string>

#include "digitalsim.h"

namespace sim
{
	/**
	 * @brief
	 * A construct that passes on a clock pulse only if the enable was high at the rising clock transition.
	 * If at rising transition the enable was low, the output remains low until the next rising clock.
	 *
	 * See: https://anysilicon.com/the-ultimate-guide-to-clock-gating/
	 */
	class clockenable : public part
	{
	private:
		wire _q;

	public:
		clockenable(const clockenable& rhs) = default;

		/* @brief creates a gated clock instance
		 * @param clk the wire that repr5esent the clock signal
		 * @param enable the wire that acts as clock enabler.
		 */
		clockenable(const sim::wire& clk, const sim::wire& enable) : clockenable("", clk, enable) {}

		/* @brief creates a gated clock instance
		 * @param name the symbolic name used for diagnostic purposes.
		 * @param clk the wire that represent the clock signal
		 * @param enable the wire that acts as clock enabler.
		 */
		clockenable(const std::string& name, const sim::wire& clk, const sim::wire& enable);

		/* @returns the gated clocksignal */
		wire q() const { return _q; }

		/* @returns the gated clocksignal */
		operator wire() const { return _q; }

		WIRE_EXTENSIONS_DECL()
	};
}

inline sim::clockenable::clockenable(const std::string& name, const sim::wire& clk, const sim::wire& enable)
	: part(clk.system().state(), "clockenable", name)
	, _q(clk.system().createwire())
{
	auto lat = gatedlatch(vector(enable), lnot(clk), low());
	_q = lat.q()[0] & clk;
}

WIRE_EXTENSIONS_IMPL(sim::clockenable)

#endif
