
#ifndef _CPU_TEST_H_
#define _CPU_TEST_H_

#include "cpu.h"

cpview::cpu createCPU();
void verifyRegisters(const char* tst, cpview::cpu& cpu, int pc, int sp, int a, int x, int flags);
int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string initcode, std::string code);

#endif
