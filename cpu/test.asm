

		.org 0xFFFA 
		.byte 0x12, 0x00	; illegal instruction vector
		.word 0x1100	; IRQ vector
		.word 0x1000	; reset vector

		.org 0x1000
		
		StackBase	= 0x800

		MOV sp, #stackbase
		mov A, #$23
		mov A, #$9f
		mov A, #$00
		sei
		nop
		cli
		sei
loop:	jmp loop
		
		.org 0x1100
		nop
		mov A,#0xff
		reti

		.org 0x1200
		nop
		nop
		nop
		nop
		jmp [0xFFFE]

		
