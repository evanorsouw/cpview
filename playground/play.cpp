
#include <iostream>
#include <memory>

#include "input.h"
#include "land.h"
#include "system.h"

int main()
{
	sim::system sys;

	auto i1 = sim::input(sys, sim::wirestate::low());
	auto i2 = sim::input(sys, sim::wirestate::high());

	auto a1 = i1 & i2;

	auto print = [&]() {
		std::cout << i1 << i2 << a1 << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
