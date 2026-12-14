; Sum of 1 through 10. Expected output: 55
.ORG 0
LDI 10
STA n
loop: LDA n
JZ done
LDA sum
ADD n
STA sum
LDA n
SUB one
STA n
JMP loop
done: LDA sum
OUT 2
HLT
n: .WORD 0
sum: .WORD 0
one: .WORD 1
