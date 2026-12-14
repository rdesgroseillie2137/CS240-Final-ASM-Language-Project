# Demonstration results

These are the two required Route 1 demonstrations. Both programs use the same
assembler/interpreter executable.

## Example 1: Sum from 1 through 10

Input program: `examples/sum.asm`

Command:

```text
./accumulator examples/sum.asm
```

Expected result: `55`

Actual result: `55`

What it demonstrates: labels, a loop, conditional branching through the zero
flag, subtraction, memory variables, and decimal output through port 2.

## Example 2: Lowercase input to uppercase output

Input program: `examples/uppercase.asm` with command-line input `hello`

Command:

```text
./accumulator examples/uppercase.asm --input hello
```

Expected result: `HELLO`

Actual result: `HELLO`

What it demonstrates: character input through port 0, EOF detection, arithmetic
and bitwise operations, a loop, conditional branching, and character output
through port 1.

## Additional check: Multiplication

Command:

```text
./accumulator examples/multiply.asm
```

Expected result: `42`

Actual result: `42`
