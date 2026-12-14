; Lowercase input becomes uppercase. Expected input hello -> HELLO
.ORG 0
loop: IN 0
INC
JZ done
SUB one
AND mask
OUT 1
JMP loop
done: HLT
one: .WORD 1
mask: .WORD 0xFFDF
