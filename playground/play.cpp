
#include <iostream>
#include <memory>

#include "digitalsim.h"

int main()
{
	sim::system sys;

	sim::clock clk(sys, 8);
	auto gate = clk;
	sim::gatedlatch counter(3, gate);
	sim::input updown(sys);
	sim::mux mx(clk, sim::vector::fromLiteral(sys, 3, -1), sim::vector::fromLiteral(sys, 3, 1));
	counter = mx;

	auto print = [&]() {
		std::cout << clk << " mx:" << mx << " gate:"<<gate<<" cnt:" << counter << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
