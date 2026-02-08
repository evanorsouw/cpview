      .org $FFFE
      .word 0x1000
      .org $0400
      .word $2000
      .org $1000
      mov sp,#$0800
      jsr [$0400]
      mov a,#1
      .org $2000   
      nop