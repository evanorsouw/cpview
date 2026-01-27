
RESET_VECTOR = 0x1000
IRQ_VECTOR = 0x1200

.org $FFFE
.word RESET_VECTOR

.org $FFFC
.word IRQ_VECTOR

.org RESET_VECTOR
mov sp,#$800
mov x,#$1234
mov a,#$ff
psh a
pop f
leax 1+x
nop

.org IRQ_VECTOR
mov a,#$55
reti