      .org $FFFE
      .word 0x1000
      .org $1000
      mov Y,#10       ; copy N bytes
      mov A,#1
      mov X,#$1020
      set [x],A    ; to $2000
