
#include <iostream>
#include <memory>

#include "input.h"
#include "land.h"
#include "system.h"

int main()
{
	sim::system sys;

	auto a1 = sim::land(sys, 2);
	auto a2 = sim::land(sys, 2);
	auto a3 = sim::land(sys, a1, a2);

	//auto i1 = sim::input(sys, sys.low());
	//auto i2 = sim::input(sys, sys.high());

	//i1 = i1 & i2;

	a1.setinput(0, sys.high());
	a1.setinput(1, sys.high());

	auto print = [&]() {
		std::cout << a1 << a2 << a3 << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
