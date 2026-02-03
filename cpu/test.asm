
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
mov a,[$FFFA]
nop
nop
nop
nop

.org IRQ_VECTOR
mov a,#$55
reti

.org ILLEGAL_VECTOR
.byte 0x81
nop
reti