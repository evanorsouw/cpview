`PCREL` and `PC+8` may be used interchangably but upon dissambly each instruction has a preference.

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

## Detailed Descriptions

### Register Modes

#### Register Direct
- **Syntax**: `A`, `X`, `Y`, `F`, `SP`
- **Description**: The operand is a CPU register
- **Examples**: `mov a, x`, `psh f`, `mov sp, x`

#### All Registers
- **Syntax**: `ALL`
- **Description**: Push or pop all registers (A, X, Y, F, PC)
- **Examples**: `psh all`, `pop all`

### Immediate Modes

#### 8-bit Immediate (`#8`)
- **Syntax**: `#$xx` or `#nn`
- **Description**: 8-bit literal value follows the opcode
- **Range**: 0-255 or -128 to 127
- **Examples**: `mov a, #$42`, `and a, #$0F`, `adc a, #10`

#### 16-bit Immediate (`#16`)
- **Syntax**: `#$xxxx` or `#nnnn`
- **Description**: 16-bit literal value follows the opcode (big-endian)
- **Range**: 0-65535 or -32768 to 32767
- **Examples**: `mov x, #$1234`, `mov sp, #$8000`

### Direct Addressing Modes

#### Absolute (`16`)
- **Syntax**: `$xxxx` or label
- **Description**: 16-bit address follows the opcode
- **Examples**: `mov a, $1234`, `jmp target`, `inc counter`

#### Indexed X (`16+X`)
- **Syntax**: `$xxxx+X` or `label+X`
- **Description**: Effective address = base address + X register
- **Examples**: `mov a, $1000+x`, `mov table+x, a`

#### Indexed Y (`16+Y`)
- **Syntax**: `$xxxx+Y` or `label+Y`
- **Description**: Effective address = base address + Y register
- **Examples**: `mov a, $1000+y`, `mov buffer+y, a`

### Indirect Addressing Modes

#### Absolute Indirect (`[16]`)
- **Syntax**: `[$xxxx]` or `[label]`
- **Description**: Address at location points to actual operand
- **Examples**: `mov a, [$1234]`, `jmp [vector]`

#### Indexed Indirect X (`[16+X]`)
- **Syntax**: `[$xxxx+X]` or `[label+X]`
- **Description**: (base + X) points to address of operand
- **Examples**: `mov a, [$1000+x]`

#### Indexed Indirect Y (`[16+Y]`)
- **Syntax**: `[$xxxx+Y]` or `[label+Y]`
- **Description**: (base + Y) points to address of operand
- **Examples**: `mov a, [$1000+y]`

#### Register Indirect (`[X]`, `[Y]`)
- **Syntax**: `[X]` or `[Y]`
- **Description**: X or Y register contains the address
- **Examples**: `mov a, [x]`, `mov [y], a`

#### Post-Increment (`[X+]`, `[Y+]`)
- **Syntax**: `[X+]` or `[Y+]`
- **Description**: Use address in register, then increment register
- **Examples**: `mov a, [x+]`, `mov [y+], a`

#### Pre-Decrement (`[-X]`, `[-Y]`)
- **Syntax**: `[-X]` or `[-Y]`
- **Description**: Decrement register, then use as address
- **Examples**: `mov a, [-x]`, `mov [-y], a`

### Stack-Relative Mode

#### Stack Pointer + Offset (`[SP+8]`)
- **Syntax**: `[SP+nn]`
- **Description**: Access memory at SP + unsigned 8-bit offset
- **Range**: 0-255
- **Examples**: `mov a, [sp+4]`, `lea x, [sp+8]`

### PC-Relative Modes

#### PC + Offset (`[PC+8]`)
- **Syntax**: `[PC+nn]` or `[PC-nn]`
- **Description**: Access memory relative to current PC
- **Range**: -128 to +127
- **Examples**: `mov a, [pc+10]`, `lea x, [pc-5]`

#### Branch Relative (`pcrel`)
- **Syntax**: `label` (for branch instructions)
- **Description**: Signed 8-bit offset from next instruction
- **Range**: -128 to +127 bytes from branch
- **Examples**: `beq loop`, `bne skip`, `bcs carry_set`

## Instruction Coverage by Addressing Mode

### ALU Instructions (ADC, SBC, AND, OR, XOR)

| Mode | ADC | SBC | AND | OR | XOR |
|------|-----|-----|-----|-----|-----|
| `a, 16` | 128 | 192 | 144 | 160 | 176 |
| `a, [sp+8]` | 129 | 193 | 145 | 161 | 177 |
| `a, 16+x` | 130 | 194 | 146 | 162 | 178 |
| `a, 16+y` | 131 | 195 | 147 | 163 | 179 |
| `a, [pc+8]` | 132 | 196 | 148 | 164 | 180 |
| `a, [16]` | 133 | 197 | 149 | 165 | 181 |
| `a, [16+x]` | 134 | 198 | 150 | 166 | 182 |
| `a, [16+y]` | 135 | 199 | 151 | 167 | 183 |
| `a, [x]` | 136 | 200 | 152 | 168 | 184 |
| `a, [y]` | 137 | 201 | 153 | 169 | 185 |
| `a, [x+]` | 138 | 202 | 154 | 170 | 186 |
| `a, [y+]` | 139 | 203 | 155 | 171 | 187 |
| `a, [-x]` | 140 | 204 | 156 | 172 | 188 |
| `a, [-y]` | 141 | 205 | 157 | 173 | 189 |
| `a, #8` | 142 | 206 | 158 | 174 | 190 |

### MOV Instructions (subset)

| Mode | To A | From A |
|------|------|--------|
| `16` | 16 | 32 |
| `[sp+8]` | 17 | 33 |
| `16+x` | 18 | 34 |
| `16+y` | 19 | 35 |
| `[pc+8]` | 20 | 36 |
| `[16]` | 21 | 37 |
| `[16+x]` | 22 | 38 |
| `[16+y]` | 23 | 39 |
| `[x]` | 24 | 40 |
| `[y]` | 25 | 41 |
| `[x+]` | 26 | 42 |
| `[y+]` | 27 | 43 |
| `[-x]` | 28 | 44 |
| `[-y]` | 29 | 45 |

### Branch Instructions

| Instruction | Opcode | Condition |
|-------------|--------|-----------|
| `beq` | 240 | Z=1 (equal) |
| `bne` | 241 | Z=0 (not equal) |
| `bmi` | 242 | N=1 (minus) |
| `bpl` | 243 | N=0 (plus) |
| `bcs` | 244 | C=1 (carry set) |
| `bcc` | 245 | C=0 (carry clear) |
| `bvs` | 246 | V=1 (overflow set) |
| `bvc` | 247 | V=0 (overflow clear) |
| `blt` | 248 | N!=V (less than) |
| `bge` | 249 | N=V (greater or equal) |
