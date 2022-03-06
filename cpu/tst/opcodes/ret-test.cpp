//
//#include "gtest/gtest.h"
//#include "gmock/gmock.h"
//
//#include "cpu.h"
//#include "digitalsim.h"
//#include "cpu_test.h"
//
//TEST(cpu_tests, opcode_ret)
//{
//    // arrange
//    auto cpu = createCPU();
//    sim::memory ram(cpu.getsystem(), 16, 8);
//
//    // act
//    auto cycles = executeTillEnd(cpu, ram,
//        "mov a, #1\n"
//        "jsr 8\n"
//        "-\n"
//        "jmp 11\n"
//        "mov a, #2\n"
//		"ret");
//
//    // assert
//    EXPECT_EQ(cycles, 2 + cpu.getInstruction());
//    verifyRegisters(cpu, 6, 0xFFFF, 1, 0, 0, FLAGS_NONE);
//}
//
//TEST(cpu_tests, opcode_jnz_not_taken)
//{
//    // arrange
//    auto cpu = createCPU();
//    sim::memory ram(cpu.getsystem(), 16, 8);
//
//    // act
//    auto cycles = executeTillEnd(cpu, ram,
//        "mov a, #0\n"
//        "-\n"
//        "jnz 6\n"
//        "mov a, #200\n");
//
//    // assert
//    EXPECT_EQ(cycles, 2 + cpu.getInstruction("mov a,#200").size());
//    verifyRegisters(cpu, 6, 0xFFFF, 200, 0, 0, FLAGS_N);
//}
//
