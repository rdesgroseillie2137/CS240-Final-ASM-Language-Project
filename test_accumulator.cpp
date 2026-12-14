#define ACCUMULATOR_NO_MAIN
#include "accumulator.cpp"
#include <cassert>
#include <iostream>

static Machine runProgram(const std::string& source, const std::string& input = "") {
    IO io; io.input = input; return Machine(assemble(source), io).run();
}
static std::string readFile(const std::string& path) { std::ifstream f(path); std::stringstream s; s << f.rdbuf(); return s.str(); }
int main() {
    int passed = 0;
    auto check = [&](bool condition, const char* name) { if (!condition) { std::cerr << "FAIL: " << name << '\n'; return false; } ++passed; return true; };
    check(runProgram(readFile("examples/sum.asm")).io.output == "55", "sum example");
    check(runProgram(readFile("examples/uppercase.asm"), "hello").io.output == "HELLO", "uppercase example");
    check(runProgram(readFile("examples/multiply.asm")).io.output == "42", "multiply example");
    check(runProgram("LDI 10\nHLT").acc == 10, "LDI");
    check(runProgram("LDA x\nADD y\nHLT\nx: .WORD 0xFFFF\ny: .WORD 1").c, "add carry");
    check(runProgram("LDI 0\nSUB x\nHLT\nx: .WORD 1").c, "sub borrow");
    check(runProgram("LDA x\nSHL\nSHR\nHLT\nx: .WORD 0x8001").acc == 1, "shifts");
    check(runProgram("CALL f\nLDI 9\nHLT\nf: LDI 4\nRET").acc == 9, "call return");
    check(runProgram("IN 0\nINC\nHLT").z, "EOF input");
    try { assemble("FOO 3"); check(false, "unknown mnemonic"); } catch (const AssemblerError&) { check(true, "unknown mnemonic"); }
    try { assemble("x: HLT\nx: HLT"); check(false, "duplicate label"); } catch (const AssemblerError&) { check(true, "duplicate label"); }
    try { assemble("LDA"); check(false, "missing operand"); } catch (const AssemblerError&) { check(true, "missing operand"); }
    try { assemble("INC 5"); check(false, "extra operand"); } catch (const AssemblerError&) { check(true, "extra operand"); }
    try { runProgram("RET"); check(false, "stack underflow"); } catch (const MachineFault&) { check(true, "stack underflow"); }
    check(runProgram("JMP start\n.ORG 10\nstart: LDI 7\nOUT 2\nHLT").io.output == "7", ".ORG directive");
    check(runProgram("LDI 0x0F\nNOT\nAND mask\nHLT\nmask: .WORD 0x00FF").acc == 0x00F0, "logic and NOT");
    check(runProgram("LDI 5\nOUT 2\nHLT").io.output == "5", "decimal output port");
    check(runProgram("LDI 65\nOUT 1\nHLT").io.output == "A", "character output port");
    check(runProgram("LDA x\nINC\nHLT\nx: .WORD 0xFFFF").acc == 0 && runProgram("LDA x\nINC\nHLT\nx: .WORD 0xFFFF").c, "increment wraparound");
    try { assemble("LDI 4096"); check(false, "immediate overflow"); } catch (const AssemblerError&) { check(true, "immediate overflow"); }
    try { assemble("x: HLT\nCALL x\nHLT"); check(true, "valid label reference"); } catch (...) { check(false, "valid label reference"); }
    try { assemble("ORG: HLT"); check(false, "label mnemonic conflict"); } catch (const AssemblerError&) { check(true, "label mnemonic conflict"); }
    try { assemble("LDI missing\nHLT"); check(false, "undefined symbol"); } catch (const AssemblerError&) { check(true, "undefined symbol"); }
    try { assemble("LDI 1\n.ORG 4096\nHLT"); check(false, "ORG overflow"); } catch (const AssemblerError&) { check(true, "ORG overflow"); }
    try { runProgram(".WORD 0xEFFF"); check(false, "illegal instruction"); } catch (const MachineFault&) { check(true, "illegal instruction"); }
    try { runProgram("CALL f\nHLT\nf: CALL f"); check(false, "stack overflow"); } catch (const MachineFault&) { check(true, "stack overflow"); }
    try {
        Machine machine(assemble("loop: JMP loop"));
        machine.maxSteps = 20;
        machine.run();
        check(false, "step limit");
    } catch (const MachineFault&) { check(true, "step limit"); }
    check(runProgram("LDI 3 ; inline comment\nADD one, ; comma accepted\nHLT\none: .WORD 4").acc == 7, "comments and commas");
    std::cout << passed << " tests passed\n"; return passed == 28 ? 0 : 1;
}
