
   RESET_VECTOR = 0x1000
   IRQ_VECTOR = 0x1100
   ILLEGAL_VECTOR = 0x1203

   .org $FFFE
   .word RESET_VECTOR

   .org $FFFC
   .word IRQ_VECTOR

   .org $FFFA
   .word ILLEGAL_VECTOR

   .org RESET_VECTOR-0x100
words:
   .dword $0180FF70
   .dword $80800190

   .org RESET_VECTOR
      mov x, #words+4
      mov y, #words+8
      mov a, [-x]
      sec
      sbc a, [-y]
      mov [x], a
      mov a, [-x]
      sbc a, [-y]
      mov [x], a
      mov a, [-x]
      sbc a, [-y]
      mov [x], a
      mov a, [-x]
      sbc a, [-y]
      mov [x], a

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

