
   RESET_VECTOR = 0x1005
   IRQ_VECTOR = 0x1100
   ILLEGAL_VECTOR = 0x1200

   .org $FFFE
   .word RESET_VECTOR

   .org $FFFC
   .word IRQ_VECTOR

   .org $FFFA
   .word ILLEGAL_VECTOR

   .org RESET_VECTOR
      mov sp,#$800
      mov a,#1
      psh a
      mov a,#2
      psh a
      mov a,#3
      psh a
      mov a,#4
      psh a
      mov x,[sp+0]
      mov a,[sp+1]
      mov a,[sp+2]
      nop
      nop

   .org $1040
vecs:
   .word data, data+1, data+2, data+3, data+4, data+5

   .org $1050
data:
   .byte 0,1,2,3,0x84,0xf5,6,7,8

   .org IRQ_VECTOR
   mov a,#$55
   reti

   .org ILLEGAL_VECTOR
   .byte 0x81
   nop
   reti

