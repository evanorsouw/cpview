
#include "digitalsim.h"
#include "microcode.h"

sim::microcode::microcode(vector instruction)
	: part(instruction.getsystem(), "microcode")
	, _decoded(instruction.getsystem(), 24)
{
	sim::memory rom(getsystem(), 11, 24);
	rom.setaddress(instruction.prepend(_decoded.sub(0, 3)));
	_decoded = rom.q();

	rom.setword(0 * 8 + 0, 0b001000000000000000000000);
	rom.setword(0 * 8 + 1, 0b000000000000000000000000);
	rom.setword(0 * 8 + 2, 0b000000000000000000000000);
	rom.setword(0 * 8 + 3, 0b000000000000000000000000);
}
