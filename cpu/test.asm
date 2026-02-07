       .org $FFFE
       .word 0x1200
       .org $FFFA
       .word 0x1000
       .org $1000
       mov A, #$98
       reti
       .org $1200
       mov sp, #$800
       .byte 0xff    ; illegal instruction
       mov x, #1
       nop