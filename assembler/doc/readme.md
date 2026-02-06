
addressing modes:

|mode|use & syntax|description|
|--|--|:--|
| `PCREL` | `bcc $1000`<br/>`bne loop` | A PC relative address, the operand is an 16bit absolute address that is converted to a PC relative 8bit offset. |
| `[PC+8]` | `mov a,[pc-4]` | A PC relative address, the offset is explicitly provided as a signed 8bit value in range [-128,127] or [0x00,0xFF]. | 
| `[SP+8]` | `mov a,[SP+19]` | A SP relative offset. The offset is explicitly provided as an unsigned 8bit value in range [0,255] or [0x00,0xFF]. | 
| `#8` | `mov a,#12` | a literal 8 bit value in range [-128,255] or [0x00,0xFF] |
| `#16` | `mov x,#1234` | a literal 16bit value in range [-32768,32767] or [0x0000,0xFFFF] |
| `16` | `mov a,$1000` | A absolute 16 bit address. |
| `[16]` | `mov a,[$1000]` | A indirect address stored as the given address. |

`PCREL` and `PC+8` may be used interchangably but upon dissambly each instruction has a preference.
