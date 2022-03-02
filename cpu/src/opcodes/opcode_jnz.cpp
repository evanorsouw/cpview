
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jnz(uint8_t opcode)
{
	return instruction(opcode, "JNZ", operand::PCRelative, operand::None)
		.addr("pc").addroff(0).busrd().addrinc("bus").clock("pc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load")
		.branch("!Z")
		.addrinc(1).clock("pc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

//
//; jnz <offset>
//; flags: -
//{ opcode = 20,
//mnemonic = JNZ,
//operand1 = PC + <8>,
//condition = !Z,
//    {
//      seladdr = pc,seladdroff = 0,busrd,
//      seladdrinc = bus,clkpc
//}, {
//  seladdr = pc,seladdroff = 0,busrd,
//  seladdrinc = 1,clkpc,
//  clkload
//}
// else {
// seladdr = pc, seladdroff = 0, busrd,
//     seladdrinc = 1, clkpc
//  }, {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clkload
//  }
//}