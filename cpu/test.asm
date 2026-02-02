
RESET_VECTOR = 0x1000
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
mov a,pc-5
sei
beq skip
mov a,#1
skip:
mov a,#2


.org IRQ_VECTOR
mov a,#$55
reti

.org ILLEGAL_VECTOR
nop
nop
reti