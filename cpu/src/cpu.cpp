
#include "cpu.h"
#include "digitalsim.h"

sim::cpu::cpu(sim::system sys)
	: part(sys, "")
	, _address(vector(sys, 16))
	, _data(vector(sys, 8))
{
}

