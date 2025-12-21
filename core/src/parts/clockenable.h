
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
		sim::wire _q;

	public:
		clockenable(const clockenable& rhs) = default;
		clockenable(const sim::wire& clk, const sim::wire& enable) : clockenable("", clk, enable) {}
		clockenable(const std::string& name, const sim::wire& clk, const sim::wire& enable);

		operator wire() const { return _q; }

		wire out() const { return _q; }
	};
}

#endif
