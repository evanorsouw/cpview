
#include <iostream>
#include <memory>

#include "input.h"
#include "land.h"
#include "system.h"

int main()
{
	sim::system sys;

	auto i1 = sim::input(sys, sim::wirestate::high());
	auto i2 = sim::input(sys, sim::wirestate::high());

	sim::land a1(sys, i1, i2);
	auto a2 = a1 & sys.high();

	auto print = [&]() {
		std::cout << i1 << i2 << a1 << a2 << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
