
#include "instruction.h"
#include "operand.h"

using namespace cpview;

static instruction opcode_jxx(uint8_t opcode, const char* mnemonic, const char* condition)
{
	return instruction(opcode, mnemonic, operand::PCRelative, operand::None)
		.addr("pc").addroff(0).busrd().addrinc("bus").clock("pc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load")
		.branch(condition)
		.addrinc(1).clock("pc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

instruction opcode_jzs(uint8_t opcode)
{
	return opcode_jxx(opcode, "JZS", "Z");
}

instruction opcode_jzc(uint8_t opcode)
{
	return opcode_jxx(opcode, "JZC", "!Z");
}

instruction opcode_jcs(uint8_t opcode)
{
	return opcode_jxx(opcode, "JCS", "C");
}

instruction opcode_jcc(uint8_t opcode)
{
	return opcode_jxx(opcode, "JCC", "!C");
}

instruction opcode_jns(uint8_t opcode)
{
	return opcode_jxx(opcode, "JNS", "N");
}

instruction opcode_jnc(uint8_t opcode)
{
	return opcode_jxx(opcode, "JNC", "!N");
}
