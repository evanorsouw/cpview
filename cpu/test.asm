      .org $FFFE
      .word 0x1000
      .org $302
      .word $1300
      .org $1000
      mov x,#0x0102
      jmp [$0200+X]
      mov a,#1
      .org $1300
      nop