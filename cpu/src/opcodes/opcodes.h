
#ifndef _OPCODES_H_
#define _OPCODES_H_

#include "instruction.h"

extern cpview::instruction opcode_res(uint8_t opcode);
extern cpview::instruction opcode_nop(uint8_t opcode);
extern cpview::instruction opcode_inc_x(uint8_t opcode);
extern cpview::instruction opcode_dec_x(uint8_t opcode);
extern cpview::instruction opcode_inc_abs(uint8_t opcode);
extern cpview::instruction opcode_dec_abs(uint8_t opcode);
extern cpview::instruction opcode_mov_x_lit(uint8_t opcode);
extern cpview::instruction opcode_mov_x_abs(uint8_t opcode);
extern cpview::instruction opcode_mov_x_ind(uint8_t opcode);
extern cpview::instruction opcode_mov_a_lit(uint8_t opcode);
extern cpview::instruction opcode_mov_a_abs(uint8_t opcode);
extern cpview::instruction opcode_mov_a_ind(uint8_t opcode);
extern cpview::instruction opcode_mov_a_idx(uint8_t opcode);
extern cpview::instruction opcode_mov_a_idxind(uint8_t opcode);
extern cpview::instruction opcode_mov_a_indidx(uint8_t opcode);
extern cpview::instruction opcode_jnz(uint8_t opcode);
extern cpview::instruction opcode_jz(uint8_t opcode);
extern cpview::instruction opcode_jmp_abs(uint8_t opcode);
extern cpview::instruction opcode_jmp_ind(uint8_t opcode);
extern cpview::instruction opcode_jmp_idxind(uint8_t opcode);
extern cpview::instruction opcode_jsr_abs(uint8_t opcode);
extern cpview::instruction opcode_jsr_ind(uint8_t opcode);
extern cpview::instruction opcode_jir_abs(uint8_t opcode);
extern cpview::instruction opcode_ret(uint8_t opcode);
extern cpview::instruction opcode_reti(uint8_t opcode);

#endif
