//
//#ifndef _CPU_TEST_H_
//#define _CPU_TEST_H_
//
//#include "cpu.h"
//
//#define FLAGS_NONE (0b0000)
//#define FLAGS_N    (0b0001)
//#define FLAGS_Z    (0b0010)
//#define FLAGS_ZN   (0b0011)
//#define FLAGS_C    (0b0100)
//#define FLAGS_CN   (0b0101)
//#define FLAGS_CZ   (0b0110)
//#define FLAGS_CZN  (0b0111)
//#define FLAGS_I    (0b1000)
//#define FLAGS_ICN  (0b1101)
//
//#define RESET_CYCLES  8
//
//cpview::cpu createCPU();
//cpview::cpu createCPU(const sim::input &irq);
//uint32_t assemble(cpview::cpu& cpu, sim::memory& ram, uint32_t address, std::string code);
//int executeTill(cpview::cpu& cpu, uint32_t address, int maxCycles=1000);
//void verifyRegisters(cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags);
//void verifyRegisters(const char* tst, cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags);
//
///**
// * Execute a block of code until the PC is at the address just behind the provided code.
// * @cpu the cpu to execute it on
// * @ram the memory that is used to store the code in.
// * @code the code to execute, 1 instruction per line, a line containing "-" is treated as separated between init-code and test code.
// * @maxCycles The number of cycles after which the call should abort.
// * @return the number of clock cycles the code took to execute the test code (so excluding init-code).
// */
//int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string code, int maxCycles = 1000);
//
//#endif
