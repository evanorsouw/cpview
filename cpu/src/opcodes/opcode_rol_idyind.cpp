//
//#include "instruction.h"
//#include "operand.h"
//
//using namespace cpview;
//
//instruction opcode_xor_a_idyind(uint8_t opcode)
//{
//	return instruction(opcode, "XOR", operand::A, operand::IndexedYIndirect)
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
//		.nextStep()
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
//		.nextStep()
//		.addr("tmp2").addroff("y").busrd().addrinc(1).clock("tmp1", "tmp2h")
//		.nextStep()
//		.addr("tmp1").addroff("y").busrd().clock("tmp2l")
//		.nextStep()
//		.addr("tmp2").addroff(0).busrd()
//		.func("xor").alua("a").alub("bus").regin("alu").clock("a", "nz")//.flags("calc")
//		.nextStep()
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
//}
