//
//#include <iostream>
//#include <iomanip>
//
//#include "core/bus.h"
//#include "core/and.h"
//#include "core/clock.h"
//#include "core/dff.h"
//#include "core/high.h"
//#include "core/input.h"
//#include "core/latch.h"
//#include "core/low.h"
//#include "core/nand.h"
//#include "core/not.h"
//#include "core/or.h"
//#include "core/clockedlatch.h"
//#include "core/system.h"
//#include "core/vector.h"
//#include "core/xnor.h"
//#include "core/xor.h"
//#include "core/mux.h"
//#include "reactive/subject.h"
//#include "reactive/subscription.h"
//#include "parts/74269.h"
//
//void a()
//{
//	sim::system sys;
//
//	sim::clock clk1(sys, 10, "clk1");
//	sim::clock clk2(sys, 20, "clk2");
//
//	auto one = sim::high(sys);
//	auto zero = sim::low(sys);
//
//	sim::vector v1(sys, 8);
//	v1[0] = v1[1] = v1[2] = v1[3] = v1[4] = v1[5] = v1[6] = v1[7] = one;
//	sim::vector v2(sys, 8);
//	v2[0] = v2[1] = v2[2] = v2[3] = v2[4] = v2[5] = v2[6] = v2[7] = zero;
//	sim::vector v3(sys, 8);
//	v3 = 0xAA;
//
//	sim::vector selector(sys, clk2, clk1);
//	sim::mux m1(sys, 8, 2);
//	m1.input(0, v1).input(1, v2).input(3,v3);
//	m1.sel(selector);
//
//	sim::bus b1(sys, 8, sim::bus::PullDown);
//	sim::bus b2(sys, 8, 1);
//	sim::bus b3(sys, 8, -1);
//
//	b1.connect(v1);
//	b1.connect(v2);
//
//
//
//	std::function<void(int)> prt = [&](int _) {
//		std::cout
//			<< std::setw(6)
//			<< sys.now() << ": "
//			<< std::setw(0)
//			<< clk1 
//			<< clk2
//			<< " "
//			<< selector.getvalue()
//			<< ":"
//			<< m1.q() << " "
//			<< "\n";
//	};
//
//	int x = 0;
//	for (;;)
//	{
//		//sys.stepTillStableAfterNextEdge(clk1);
//		prt(0);
//		sys.step(1);
//	}
//}
//
//void b()
//{
//	sim::system sys;
//
//	sim::clock clk1(sys, 10, "clk1");
//	sim::clock clk2(sys, 6, "clk2");
//
//	sim::xnor g1(sys, clk1, clk2);
//
//	std::function<void(int)> prt = [&](int _) {
//		std::cout
//			<< std::setw(6)
//			<< sys.now() << ": "
//			<< std::setw(0)
//			<< clk1.outputvalue()
//			<< clk2.outputvalue()
//			<< g1.outputvalue()
//			<< "\n";
//	};
//
//	for (;;)
//	{
//		prt(0);
//		//sys.stepTillStableAfterNextEdge(clk1);
//		sys.step(1);
//	}
//}
//
//
//
void main()
{
//	a();
}

