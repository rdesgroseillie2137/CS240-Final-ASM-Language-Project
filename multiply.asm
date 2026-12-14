; Expected output: 42
.ORG 0
LDI 6
STA a
LDI 7
STA b
CALL mul
LDA prod
OUT 2
HLT
mul: LDA b
JZ mdone
SHR
STA b
JC addit
JMP shift
addit: LDA prod
ADD a
STA prod
shift: LDA a
SHL
STA a
JMP mul
mdone: RET
a: .WORD 0
b: .WORD 0
prod: .WORD 0
