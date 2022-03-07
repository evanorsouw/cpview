//
//#include "instruction.h"
//#include "operand.h"
//
//using namespace cpview;
//
//instruction opcode_xor_a_idx(uint8_t opcode)
//{
//    return instruction(opcode, "XOR", operand::A, operand::IndexedX)
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
//		.nextStep()
//		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
//		.nextStep()
//		.addr("tmp2").addroff("x").busrd()
//		.func("xor").alua("a").alub("bus").regin("alu").clock("a", "nz")//.flags("calc")
//        .nextStep()
//        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
//}
