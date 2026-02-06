      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#2
      bne end
      mov a,#5
      end: