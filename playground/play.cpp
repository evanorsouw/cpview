
#include <iostream>
#include <memory>

#include "input.h"
#include "land.h"
#include "clock.h"
#include "system.h"

int main()
{
	sim::system sys;

	auto clk1 = sim::clock(sys, 10);
	auto clk2 = sim::clock(sys, 13);

	sim::land a1(sys, clk1, clk2);

	auto print = [&]() {
		std::cout << clk1 << clk2 << a1 << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
