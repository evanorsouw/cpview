
#include "instruction.h"
#include "operand.h"

using namespace cpview;

/// <summary>
/// mov absolute,absolute
/// size:5, cycles:8
///
/// mov 1000,1234
/// before: 
///   0FFE 00 00 00 00 00
/// 
/// after:  
///   0FFE 00 00 12 34 00
///   A,X,Y: -
///   Flags: -
/// </summary>
/// <param name="opcode"></param>
/// <returns></returns>
instruction opcode_mov_abs_ptr(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::Absolute, operand::Absolute)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
        .nextStep()
        .addr("t2").addrinc(0).clock("t1")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
        .nextStep()
        .addr("t1").addroff(0).buswr().addrinc(1).alua("t2h").func("a").aluoe().clock("t1")
        .nextStep()
        .addr("t1").addroff(0).buswr().addrinc(1).alua("t2l").func("a").aluoe().clock("t1")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(0).clock("pc", "load");
}
