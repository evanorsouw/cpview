//
//#include "instruction.h"
//#include "operand.h"
//
//using namespace cpview;
//
//instruction opcode_xor_a_idy(uint8_t opcode)
//{
//    return instruction(opcode, "XOR", operand::A, operand::IndexedY)
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
//		.nextStep()
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
//		.nextStep()
//		.addr("tmp2").addroff("y").busrd()
//		.func("xor").alua("a").alub("bus").regin("alu").clock("a", "nz")//.flags("calc")
//        .nextStep()
//        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
//}
