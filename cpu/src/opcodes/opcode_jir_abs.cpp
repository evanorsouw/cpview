
#include "instruction.h"
#include "operand.h"

using namespace cpview;

/**
 * \brief used to initiate a software invoked interrupt.
 * The instruction pushes PC and flags and jumps to the provided address.
 * Use RTI to returns from this call.
 * \param opcode the numerical value associated with this instruction
 * \return
 */
instruction opcode_jir_abs(uint8_t opcode)
{
	return instruction(opcode, "JIR", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.alua("pcl").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("pch").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("flags").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.addr("t2").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
