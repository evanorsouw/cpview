
#include <iostream>
#include <memory>

#include "input.h"
#include "land.h"
#include "clock.h"
#include "system.h"

int main()
{
	sim::system sys;

	auto clk = sim::clock(sys, 10);
	auto i1 = sim::input(sys, sim::wirestate::high());
	auto i2 = sim::input(sys, sim::wirestate::high());

	sim::land a1(sys, clk, i2);
	auto a2 = a1 & sys.high();

	auto print = [&]() {
		std::cout << clk << i1 << i2 << a1 << a2 << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
