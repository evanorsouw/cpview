# CPU Addressing Modes

This document describes all addressing modes supported by the CPU as defined in `ucode.json`.

## Overview

| Category | Mode | Syntax | Description | Bytes |
|----------|------|--------|-------------|-------|
| Register | Register | `A`, `X`, `Y`, `F`, `SP` | Register operand | 0 |
| Register | All | `ALL` | All registers (for push/pop) | 0 |
| Immediate | 8-bit | `#8` | 8-bit immediate value | 1 |
| Immediate | 16-bit | `#16` | 16-bit immediate value | 2 |
| Direct | Absolute | `16` | 16-bit absolute address | 2 |
| Direct | Indexed X | `16+X` | Absolute + X register | 2 |
| Direct | Indexed Y | `16+Y` | Absolute + Y register | 2 |
| Indirect | Absolute | `[16]` | Indirect through 16-bit address | 2 |
| Indirect | Indexed X | `[16+X]` | Indirect through (address + X) | 2 |
| Indirect | Indexed Y | `[16+Y]` | Indirect through (address + Y) | 2 |
| Indirect | Register X | `[X]` | Indirect through X register | 0 |
| Indirect | Register Y | `[Y]` | Indirect through Y register | 0 |
| Indirect | Post-inc X | `[X+]` | Indirect through X, then X++ | 0 |
| Indirect | Post-inc Y | `[Y+]` | Indirect through Y, then Y++ | 0 |
| Indirect | Pre-dec X | `[-X]` | X--, then indirect through X | 0 |
| Indirect | Pre-dec Y | `[-Y]` | Y--, then indirect through Y | 0 |
| Stack | Relative | `[SP+8]` | Stack pointer + 8-bit offset | 1 |
| PC-Relative | Offset | `[PC+8]` | Program counter + signed 8-bit offset | 1 |
| PC-Relative | Branch | `pcrel` | Relative branch target (signed 8-bit) | 1 |

## Branch Instructions

| Instruction | Opcode | Condition |
|-------------|--------|-----------|
| `beq` | 76 | Z=1 (equal) |
| `bne` | 77 | Z=0 (not equal) |
| `bmi` | 78 | N=1 (minus) |
| `bpl` | 79 | N=0 (plus) |
| `bcs` | 92 | C=1 (carry set) |
| `bcc` | 93 | C=0 (carry clear) |
| `bvs` | 94 | V=1 (overflow set) |
| `bvc` | 95 | V=0 (overflow clear) |
| `bis` | 108 | I=1 (interrupt set) |
| `bic` | 109 | I=0 (interrupt clear) |

## ALU Instructions (ADC, SBC, AND, OR, XOR, CMP)

| Mode | ADC | SBC | AND | OR | XOR | CMP |
|------|-----|-----|-----|-----|-----|-----|
| `a, 16` | 128 | 192 | 144 | 160 | 176 | 240 |
| `a, [sp+8]` | 129 | 193 | 145 | 161 | 177 | 241 |
| `a, 16+x` | 130 | 194 | 146 | 162 | 178 | 242 |
| `a, 16+y` | 131 | 195 | 147 | 163 | 179 | 243 |
| `a, [pc+8]` | 132 | 196 | 148 | 164 | 180 | 244 |
| `a, [16]` | 133 | 197 | 149 | 165 | 181 | 245 |
| `a, [16+x]` | 134 | 198 | 150 | 166 | 182 | 246 |
| `a, [16+y]` | 135 | 199 | 151 | 167 | 183 | 247 |
| `a, [x]` | 136 | 200 | 152 | 168 | 184 | 248 |
| `a, [y]` | 137 | 201 | 153 | 169 | 185 | 249 |
| `a, [x+]` | 138 | 202 | 154 | 170 | 186 | 250 |
| `a, [y+]` | 139 | 203 | 155 | 171 | 187 | 251 |
| `a, [-x]` | 140 | 204 | 156 | 172 | 188 | 252 |
| `a, [-y]` | 141 | 205 | 157 | 173 | 189 | 253 |
| `a, #8` | 142 | 206 | 158 | 174 | 190 | 254 |

Note: CMP is identical to SBC but does not store the result in A (only updates flags C, V, N, Z).
