
#include <memory>

#include "and.h"
#include "system.h"

void main()
{
	auto sys = std::make_shared<sim::system>();

	auto a1 = sim:: and (sys, 2);
	auto a2 = sim:: and (sys, 2);
	auto a3 = sim:: and (sys, a1, a2);

	sys->step(1);
	sys->step(1);
	sys->step(1);
	sys->step(1);
}