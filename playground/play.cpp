
#include <iostream>
#include <memory>

#include "digitalsim.h"

int main()
{
	sim::system sys;

	sim::clock clk(sys, 9);
	auto v0 = sim::vector::fromLiteral(sys, 6, 0);
	auto v1 = sim::vector::fromLiteral(sys, 6, 1);
	auto res = sim::dff(clk, sys.high());

	sim::adder adder(v0, v1);
	auto mx = sim::mux(res, v0, adder.q());
	adder.seta(mx.q());

	auto print = [&]() {
		std::cout << "clk:"<< clk << " res:" << res << " mux:" << mx.q() << " a:" << adder.geta() << " b:" << adder.getb() << " q:" << adder << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
