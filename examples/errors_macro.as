.entry LENGTH
.extern W
MAIN: mov @r3 ,LENGTH
mcro mov
    sub @r7, LENGTH
    bne STR
endmcro
LOOP: jmp L1
prn -5
bne W
sub @r1, @r4
mcro mov 
    sub @r1, @r4
    bne END
endmcro
mov
bne L3
L1: inc K
.entry LOOP
jmp W
mov
END: stop
STR: .string "abcdef"
LENGTH: .data 6,-9,15
K: .data 22
.extern L3
