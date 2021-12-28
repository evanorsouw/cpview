
#include <iostream>
#include <memory>

#include "bus.h"
#include "driver.h"
#include "input.h"
#include "land.h"
#include "clock.h"
#include "memory.h"
#include "system.h"

int main()
{
	sim::system sys;

	sim::memory(sys, 16, 8);

	auto clk1 = sim::driver(sim::clock(sys, 10), sim::outputtype::PushPull);
	auto clk2 = sim::driver(sim::clock(sys, 13), sim::outputtype::PushPull);
	auto clk3 = sim::clock(sys, 21);

	clk1.oe(clk3);
	clk2.oe(sys.high());

	auto bus1 = sim::bus(sys, 1);

	bus1.connect({ clk1 });
	bus1.connect({ clk2 });

	auto print = [&]() {
		std::cout << clk1 << clk2 << clk3 << " bus:" << bus1 << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
