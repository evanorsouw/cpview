
#include "instruction.h"
#include "operand.h"

using namespace cpview;

/**
 * \brief used to initiate a hardware invoked interrupt.
 * The instruction pushes PC and flags and jumps to the vector stored at $0000.
 * Use RTI to return from this call.
 * \param opcode the numerical value associated with this instruction
 * \return 
 */
instruction opcode_hir(uint8_t opcode)
{
	return instruction(opcode, "hir", operand::None, operand::None)
		.alua("pcl").alub(1).func("sbc").aluoe().addr("sp").buswr().addrinc(-1).regin("alu").clock("sp", "i")
		.nextStep()
		.alua("pch").alub(0).func("sbc").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("flags").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alub(0).func("b").regin("alu").t2("data").clock("t2l", "t2h")
		.nextStep()
		.addr("t2").addrinc(1).busrd().clock("t1").regin("bus").t2("data").clock("t2h")
		.nextStep()
		.addr("t1").addroff(0).regin("bus").busrd().t2("data").clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
