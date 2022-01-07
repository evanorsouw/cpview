
#include <iostream>
#include <memory>

#include "digitalsim.h"
#include "alu.h"

int main()
{
	sim::system sys;

	sim::clock clk(sys, 10);

	auto v0 = sim::vector::fromLiteral(sys, 8, 0);
	auto v1 = sim::vector::fromLiteral(sys, 8, 1);
	auto res = sim::dff(clk, sys.high());

	sim::adder adder(v1, v1);
	auto mx = sim::mux(res, v0, adder.q());
	adder.seta(sim::clockedlatch(mx, clk));

	auto a = sim::vector::fromLiteral(sys, 8, 25);
	auto b = sim::vector::fromLiteral(sys, 8, 178);
	auto cin = sys.high();
	auto func = mx.q().sub(0, 4);
	sim::alu alu(a, b, cin, func);

	auto print = [&]() {
		std::cout << "clk:" << clk << " func:" << func << " a:" << a << " b:" << b << " cin:" << cin << " alu:" << alu.q() << ", C : " << alu.cout() << "\n";
	};

	for (;;)
	{
		sys.step(1);
		print();
	}
}
