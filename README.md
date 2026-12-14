# CS240 Final Project - C++ Accumulator Language

Authors: Riley Desgroseilliers and Quentin Goff  
Course: CS240, Section 02

## Project goal

This project turns the Part I accumulator-language specification into a runnable
toolchain. The program accepts assembly source, performs a two-pass assembly,
loads the encoded words into a 4096-word memory, and executes the program on a
16-bit accumulator machine.

The final submission demonstrates two nontrivial programs: a loop that sums the
integers 1 through 10 and a character-processing loop that converts lowercase
input to uppercase. A third multiplication example is included as an additional
check.

## Requirements

This version uses C++17 and a compiler such as `g++`. No external libraries are required.

## Build

From this folder, run:

```text
make
```

Or compile manually:

```text
g++ -std=c++17 -O2 -Wall -Wextra -pedantic accumulator.cpp -o accumulator
g++ -std=c++17 -O2 -Wall -Wextra -pedantic test_accumulator.cpp -o test_accumulator
```

## Run the examples

```text
./accumulator examples/sum.asm
./accumulator examples/uppercase.asm --input hello
./accumulator examples/multiply.asm
```

Expected outputs are `55`, `HELLO`, and `42`. The exact input, expected output,
and observed output are recorded in `DEMO_RESULTS.md`.

## Run automated tests

```text
make test
```

The test program runs 28 tests. It covers the three examples, arithmetic flags,
shifts, CALL/RET, `.ORG` and `.WORD`, logic operations, both output ports, EOF,
wraparound, invalid mnemonics, duplicate labels, undefined symbols, invalid
immediates, invalid addresses, illegal instructions, stack underflow and
overflow, the step limit, comments, commas, and operand-count errors.

## Implementation and design decisions

The C++ implementation follows the Part 1 specification. It contains a two-pass assembler and an interpreter for the 16-bit accumulator machine. The assembler supports labels, comments beginning with `;`, decimal and hexadecimal literals, `.ORG`, and `.WORD`. Port 0 reads characters and returns `0xFFFF` at EOF. Port 1 writes the low byte as a character. Port 2 writes the unsigned accumulator value in decimal. `LDI` is enforced as a 12-bit immediate. The test executable is built separately from the main executable by defining `ACCUMULATOR_NO_MAIN` before including the implementation.

## Repository contents

| File | Purpose |
|---|---|
| `accumulator.cpp` | Assembler, machine model, interpreter, and command-line interface |
| `test_accumulator.cpp` | 28 automated normal and edge-case tests |
| `examples/*.asm` | Demonstration programs |
| `DEMO_RESULTS.md` | Input, expected result, and actual result for each demo |
| `VIDEO_SCRIPT.md` | Five-minute demo outline and narration |
| `REPORT.pdf` | Five-page written report |
| `PRESENTATION.pptx` | Five-slide presentation |

## Limitations

The assembler supports the project instruction set rather than a general-purpose
assembly language. It has no macro system, no relocatable object files, and no
debugger or interactive memory viewer. Programs also stop after a configurable
step limit so an accidental infinite loop cannot run forever.

## Collaboration and sources

The instruction set and example programs came from our approved Part I
specification. The implementation uses only the C++17 standard library; no
outside code library or external data source is required. Contributions are
described in `REPORT.pdf`; revise that section if the actual division of work
needs to be stated differently before submission.
