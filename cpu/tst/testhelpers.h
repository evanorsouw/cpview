
#ifndef _TESTHELPERS_H_
#define _TESTHELPERS_H_

#include "cpu.h"

#define FLAGS_NONE   (0b000000)
#define FLAGS_Z      (0b000001)
#define FLAGS_N      (0b000010)
#define FLAGS_NZ     (0b000011)
#define FLAGS_C      (0b000100)
#define FLAGS_CZ     (0b000101)
#define FLAGS_CN     (0b000110)
#define FLAGS_CNZ    (0b000111)
#define FLAGS_V      (0b001000)
#define FLAGS_VZ     (0b001001)
#define FLAGS_VN     (0b001010)
#define FLAGS_VNZ    (0b001011)
#define FLAGS_VC     (0b001100)
#define FLAGS_VCZ    (0b001101)
#define FLAGS_VCN    (0b001110)
#define FLAGS_VCNZ   (0b001111)
#define FLAGS_I      (0b010000)
#define FLAGS_IZ     (0b010001)
#define FLAGS_IN     (0b010010)
#define FLAGS_INZ    (0b010011)
#define FLAGS_IC     (0b010100)
#define FLAGS_ICZ    (0b010101)
#define FLAGS_ICN    (0b010110)
#define FLAGS_ICNZ   (0b010111)
#define FLAGS_IV     (0b011000)
#define FLAGS_IVZ    (0b011001)
#define FLAGS_IVN    (0b011010)
#define FLAGS_IVNZ   (0b011011)
#define FLAGS_IVC    (0b011100)
#define FLAGS_IVCZ   (0b011101)
#define FLAGS_IVCN   (0b011110)
#define FLAGS_IVCNZ  (0b011111)
#define FLAGS_E      (0b100000)
#define FLAGS_EZ     (0b100001)
#define FLAGS_EN     (0b100010)
#define FLAGS_ENZ    (0b100011)
#define FLAGS_EC     (0b100100)
#define FLAGS_ECZ    (0b100101)
#define FLAGS_ECN    (0b100110)
#define FLAGS_ECNZ   (0b100111)
#define FLAGS_EV     (0b101000)
#define FLAGS_EVZ    (0b101001)
#define FLAGS_EVN    (0b101010)
#define FLAGS_EVNZ   (0b101011)
#define FLAGS_EVC    (0b101100)
#define FLAGS_EVCZ   (0b101101)
#define FLAGS_EVCN   (0b101110)
#define FLAGS_EVCNZ  (0b101111)
#define FLAGS_EI     (0b110000)
#define FLAGS_EIZ    (0b110001)
#define FLAGS_EIN    (0b110010)
#define FLAGS_EINZ   (0b110011)
#define FLAGS_EIC    (0b110100)
#define FLAGS_EICZ   (0b110101)
#define FLAGS_EICN   (0b110110)
#define FLAGS_EICNZ  (0b110111)
#define FLAGS_EIV    (0b111000)
#define FLAGS_EIVZ   (0b111001)
#define FLAGS_EIVN   (0b111010)
#define FLAGS_EIVNZ  (0b111011)
#define FLAGS_EIVC   (0b111100)
#define FLAGS_EIVCZ  (0b111101)
#define FLAGS_EIVCN  (0b111110)
#define FLAGS_EIVCNZ (0b111111)

/* @brief create a CPU instance without memory and without IRN connection */
cpview::cpu createCPU();

/* @brief create a CPU instance without memory but with an IRN connection 
 * @param irq the signal connected to the CPU's irq line
 */
cpview::cpu createCPU(const sim::input &irq);

void verifyRegisters(cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags);
void verifyRegisters(const char* tst, cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags);

/**
 * @brief Execute a block of code until the PC is at the address just behind the 
 * highest addresss of the provided code.
 * @param cpu the cpu to execute it on
 * @param ram the memory that is used to store the code in.
 * @param assembly the code to execute
 * @return the number of clock cycles the code took to execute the last provided .org section.
 */
int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string assembly);

#endif
