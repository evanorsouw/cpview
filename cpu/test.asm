
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0304
      mov y,#$0506
      mov a,#1
      beq end
      mov a,#5
      end: