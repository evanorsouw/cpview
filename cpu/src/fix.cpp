
#include "system.h"
#include "clockedlatch.h"
#include "wire.h"
#include "vector.h"

void func()
{
    sim::system sys;

    auto w1 = sys.createwire();
    auto w2 = sys.createwire();
    auto v1 = sim::vector::fromLiteral(sys, 8,  0);

    auto l1 = sim::clockedlatch(sys, 8);
    auto v2 = l1.append(v1);

    sim::wirestate a;

    std::cout << a;

}