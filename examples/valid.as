.entry LENGTH
.extern W
mcro m1
	LOOP: jmp L1
	prn -5
endmcro
MAIN: mov @r3 ,LENGTH
m1
bne W
sub @r1, @r4
bne L3
L1: inc K
.entry LOOP
jmp W
END: stop
STR: .string "abcdef"
LENGTH: .data 6,-9,15
K: .data 22
.extern L3
