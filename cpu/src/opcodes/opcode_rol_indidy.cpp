//
//#include "instruction.h"
//#include "operand.h"
//
//using namespace cpview;
//
//instruction opcode_rol_a_indidy(uint8_t opcode)
//{
//	return instruction(opcode, "ROL", operand::A, operand::IndirectIndexedY)
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
//		.nextStep()
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
//		.nextStep()
//		.addr("tmp2").addroff(0).busrd().addrinc(1).clock("tmp1", "tmp2h")
//		.nextStep()
//		.addr("tmp1").addroff(0).busrd().clock("tmp2l")
//		.nextStep()
//		.addr("tmp2").addroff("y").busrd().clock("tmp1")
//		.func("shl").alua("a").alub("bus").regin("alu").clock("a", "nz", "tmp2l")
//		.nextStep()
//		.addr("tmp1").addroff("y").buswr().func("a").alua("tmp2l")
//		.nextStep()
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
//}
