.org $FFFE
.word 0x1000
.org $1000
mov sp,#$800
mov x,#$1234
mov a,#$ff
psh a
pop f
leax 1+x
nop