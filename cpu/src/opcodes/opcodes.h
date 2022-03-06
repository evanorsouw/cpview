
#ifndef _OPCODES_H_
#define _OPCODES_H_

#include "instruction.h"

extern cpview::instruction opcode_res(uint8_t opcode);
extern cpview::instruction opcode_nop(uint8_t opcode);
extern cpview::instruction opcode_sec(uint8_t opcode);
extern cpview::instruction opcode_clc(uint8_t opcode);
extern cpview::instruction opcode_inc_x(uint8_t opcode);
extern cpview::instruction opcode_inc_y(uint8_t opcode);
extern cpview::instruction opcode_dec_x(uint8_t opcode);
extern cpview::instruction opcode_dec_y(uint8_t opcode);
extern cpview::instruction opcode_inc_abs(uint8_t opcode);
extern cpview::instruction opcode_dec_abs(uint8_t opcode);
extern cpview::instruction opcode_mov_x_imm(uint8_t opcode);
extern cpview::instruction opcode_mov_x_abs(uint8_t opcode);
extern cpview::instruction opcode_mov_x_ind(uint8_t opcode);
extern cpview::instruction opcode_mov_y_imm(uint8_t opcode);
extern cpview::instruction opcode_mov_y_abs(uint8_t opcode);
extern cpview::instruction opcode_mov_y_ind(uint8_t opcode);
extern cpview::instruction opcode_mov_a_imm(uint8_t opcode);
extern cpview::instruction opcode_mov_a_abs(uint8_t opcode);
extern cpview::instruction opcode_mov_a_ind(uint8_t opcode);
extern cpview::instruction opcode_mov_a_idx(uint8_t opcode);
extern cpview::instruction opcode_mov_a_idy(uint8_t opcode);
extern cpview::instruction opcode_mov_a_idxind(uint8_t opcode);
extern cpview::instruction opcode_mov_a_idyind(uint8_t opcode);
extern cpview::instruction opcode_mov_a_indidx(uint8_t opcode);
extern cpview::instruction opcode_mov_a_indidy(uint8_t opcode);
extern cpview::instruction opcode_jnc(uint8_t opcode);
extern cpview::instruction opcode_jns(uint8_t opcode);
extern cpview::instruction opcode_jzc(uint8_t opcode);
extern cpview::instruction opcode_jzs(uint8_t opcode);
extern cpview::instruction opcode_jcc(uint8_t opcode);
extern cpview::instruction opcode_jcs(uint8_t opcode);
extern cpview::instruction opcode_jmp_abs(uint8_t opcode);
extern cpview::instruction opcode_jmp_ind(uint8_t opcode);
extern cpview::instruction opcode_jmp_idxind(uint8_t opcode);
extern cpview::instruction opcode_jmp_idyind(uint8_t opcode);
extern cpview::instruction opcode_jsr_abs(uint8_t opcode);
extern cpview::instruction opcode_jsr_ind(uint8_t opcode);
extern cpview::instruction opcode_jir_abs(uint8_t opcode);
extern cpview::instruction opcode_ret(uint8_t opcode);
extern cpview::instruction opcode_rti(uint8_t opcode);
extern cpview::instruction opcode_psh_a(uint8_t opcode);
extern cpview::instruction opcode_psh_x(uint8_t opcode);
extern cpview::instruction opcode_psh_y(uint8_t opcode);
extern cpview::instruction opcode_psh_flags(uint8_t opcode);
extern cpview::instruction opcode_pop_a(uint8_t opcode);
extern cpview::instruction opcode_pop_x(uint8_t opcode);
extern cpview::instruction opcode_pop_y(uint8_t opcode);
extern cpview::instruction opcode_pop_flags(uint8_t opcode);

#endif
