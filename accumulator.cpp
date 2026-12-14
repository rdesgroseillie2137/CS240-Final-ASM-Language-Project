#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using Word = std::uint16_t;
constexpr int MEMORY_SIZE = 4096;
constexpr int STACK_SIZE = 16;
constexpr Word MASK = 0xFFFF;

struct AssemblerError : std::runtime_error { using std::runtime_error::runtime_error; };
struct MachineFault : std::runtime_error { using std::runtime_error::runtime_error; };

static std::string trim(const std::string& s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const auto last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}
static std::string stripComment(const std::string& line) {
    return trim(line.substr(0, line.find(';')));
}
static std::vector<std::string> tokens(const std::string& line) {
    std::string normalized = line;
    for (char& c : normalized) if (c == ',') c = ' ';
    std::istringstream in(normalized);
    std::vector<std::string> result; std::string token;
    while (in >> token) result.push_back(token);
    return result;
}
static std::string upper(std::string s) {
    for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}
static bool isMnemonic(const std::string& op) {
    static const std::vector<std::string> names = {"LDA","STA","LDI","ADD","SUB","INC","AND","XOR","NOT","SHL","SHR","JMP","JZ","JC","CALL","RET","HLT","IN","OUT"};
    return std::find(names.begin(), names.end(), op) != names.end();
}
static bool isIdentifier(const std::string& label) {
    static const std::regex pattern("[A-Za-z_][A-Za-z0-9_]*");
    return std::regex_match(label, pattern);
}
static int parseNumber(const std::string& token, bool& valid) {
    try {
        std::size_t used = 0; int base = 10;
        if (token.size() > 2 && token[0] == '0' && (token[1] == 'x' || token[1] == 'X')) base = 16;
        int value = std::stoi(token, &used, base);
        valid = used == token.size(); return value;
    } catch (...) { valid = false; return 0; }
}

struct Record { int line; int address; std::vector<std::string> parts; };

static int valueOf(const std::string& token, const std::unordered_map<std::string,int>& symbols, int line, bool address) {
    bool valid = false; int value = parseNumber(token, valid);
    if (!valid) {
        auto it = symbols.find(token);
        if (it == symbols.end()) throw AssemblerError("line " + std::to_string(line) + ": undefined symbol '" + token + "'");
        value = it->second;
    }
    const int low = address ? 0 : -32768;
    const int high = address ? MEMORY_SIZE : 65536;
    if (value < low || value >= high) throw AssemblerError("line " + std::to_string(line) + ": operand out of range");
    return value;
}

static std::vector<Word> assemble(const std::string& source) {
    std::unordered_map<std::string,int> symbols; std::vector<Record> records; int pc = 0;
    std::istringstream input(source); std::string raw; int lineNo = 0;
    while (std::getline(input, raw)) {
        ++lineNo; std::string line = stripComment(raw); if (line.empty()) continue;
        auto colon = line.find(':');
        if (colon != std::string::npos) {
            std::string label = trim(line.substr(0, colon));
            if (!isIdentifier(label)) throw AssemblerError("line " + std::to_string(lineNo) + ": invalid label");
            if (isMnemonic(upper(label)) || upper(label) == "ORG" || upper(label) == "WORD") throw AssemblerError("line " + std::to_string(lineNo) + ": label conflicts with a mnemonic");
            if (symbols.count(label)) throw AssemblerError("line " + std::to_string(lineNo) + ": duplicate label '" + label + "'");
            symbols[label] = pc; line = trim(line.substr(colon + 1)); if (line.empty()) continue;
        }
        auto parts = tokens(line); std::string op = upper(parts[0]);
        if (op == ".ORG") {
            if (parts.size() != 2) throw AssemblerError("line " + std::to_string(lineNo) + ": .ORG requires one operand");
            pc = valueOf(parts[1], symbols, lineNo, true); records.push_back({lineNo, pc, parts}); continue;
        }
        if (op == ".WORD") {
            if (parts.size() != 2) throw AssemblerError("line " + std::to_string(lineNo) + ": .WORD requires one operand");
            records.push_back({lineNo, pc++, parts}); continue;
        }
        if (!isMnemonic(op)) throw AssemblerError("line " + std::to_string(lineNo) + ": unknown mnemonic '" + parts[0] + "'");
        const bool noArg = op == "INC" || op == "NOT" || op == "SHL" || op == "SHR" || op == "RET" || op == "HLT";
        if ((noArg && parts.size() != 1) || (!noArg && parts.size() != 2)) throw AssemblerError("line " + std::to_string(lineNo) + ": wrong number of operands for '" + op + "'");
        records.push_back({lineNo, pc++, parts});
        if (pc > MEMORY_SIZE) throw AssemblerError("program exceeds memory");
    }
    std::vector<Word> memory(MEMORY_SIZE, 0);
    for (const Record& record : records) {
        const auto& p = record.parts; const std::string op = upper(p[0]); std::uint32_t encoded = 0;
        if (op == ".ORG") continue;
        if (op == ".WORD") encoded = static_cast<std::uint32_t>(valueOf(p[1], symbols, record.line, false)) & MASK;
        else if (op == "HLT") encoded = 0x0000;
        else if (op == "RET") encoded = 0xB000;
        else if (op == "INC") encoded = 0xE100;
        else if (op == "NOT") encoded = 0xE000;
        else if (op == "SHL") encoded = 0xE200;
        else if (op == "SHR") encoded = 0xE300;
        else if (op == "LDI") {
            int immediate = valueOf(p[1], symbols, record.line, false);
            if (immediate < 0 || immediate > 0xFFF) throw AssemblerError("line " + std::to_string(record.line) + ": LDI immediate out of 12-bit range");
            encoded = 0xF000 | static_cast<unsigned>(immediate);
        } else if (op == "IN" || op == "OUT") {
            int port = valueOf(p[1], symbols, record.line, true); if (port > 0xFFF) throw AssemblerError("port out of range");
            encoded = (op == "IN" ? 0xC000 : 0xD000) | static_cast<unsigned>(port);
        } else {
            static const std::unordered_map<std::string,int> bases = {{"LDA",0x1000},{"STA",0x2000},{"ADD",0x3000},{"SUB",0x4000},{"AND",0x5000},{"XOR",0x6000},{"JMP",0x7000},{"JZ",0x8000},{"JC",0x9000},{"CALL",0xA000}};
            encoded = bases.at(op) | static_cast<unsigned>(valueOf(p[1], symbols, record.line, true));
        }
        memory[record.address] = static_cast<Word>(encoded & MASK);
    }
    return memory;
}

struct IO {
    std::string input, output; std::size_t position = 0;
    Word read(int port) { if (port != 0 || position >= input.size()) return port == 0 ? MASK : 0; return static_cast<Word>(static_cast<unsigned char>(input[position++])); }
    void write(int port, Word value) { if (port == 1) output += static_cast<char>(value & 0xFF); else if (port == 2) output += std::to_string(value); }
};

class Machine {
public:
    std::vector<Word> memory; IO io; int pc = 0; Word acc = 0; bool z = false, c = false, halted = false; std::vector<int> stack; int steps = 0, maxSteps = 100000;
    Machine(std::vector<Word> mem, IO input = {}) : memory(std::move(mem)), io(std::move(input)) {}
    Machine& run() { while (!halted) { if (steps >= maxSteps) throw MachineFault("step limit exceeded"); step(); } return *this; }
private:
    void setAcc(std::uint32_t value) { acc = static_cast<Word>(value & MASK); z = acc == 0; }
    void step() {
        Word instruction = memory[pc]; pc = (pc + 1) & 0xFFF; ++steps; int op = instruction >> 12; int arg = instruction & 0xFFF;
        if (instruction == 0) { halted = true; return; }
        if (op == 1) setAcc(memory[arg]);
        else if (op == 2) memory[arg] = acc;
        else if (op == 3) { std::uint32_t total = acc + memory[arg]; c = total > MASK; setAcc(total); }
        else if (op == 4) { Word value = memory[arg]; c = acc < value; setAcc(static_cast<std::uint32_t>(acc - value)); }
        else if (op == 5) setAcc(acc & memory[arg]);
        else if (op == 6) setAcc(acc ^ memory[arg]);
        else if (op == 7) pc = arg;
        else if (op == 8) { if (z) pc = arg; }
        else if (op == 9) { if (c) pc = arg; }
        else if (op == 10) { if (stack.size() >= STACK_SIZE) throw MachineFault("return stack overflow"); stack.push_back(pc); pc = arg; }
        else if (op == 11) { if (stack.empty()) throw MachineFault("return stack underflow"); pc = stack.back(); stack.pop_back(); }
        else if (op == 12) setAcc(io.read(arg));
        else if (op == 13) io.write(arg, acc);
        else if (instruction == 0xE000) setAcc(~acc);
        else if (instruction == 0xE100) { c = acc == MASK; setAcc(acc + 1); }
        else if (instruction == 0xE200) { c = (acc >> 15) & 1; setAcc(acc << 1); }
        else if (instruction == 0xE300) { c = acc & 1; setAcc(acc >> 1); }
        else if (op == 15) setAcc(arg);
        else throw MachineFault("illegal instruction");
    }
};

#ifndef ACCUMULATOR_NO_MAIN
int main(int argc, char** argv) {
    if (argc < 2) { std::cerr << "Usage: accumulator <program.asm> [--input text]\n"; return 2; }
    try {
        std::ifstream file(argv[1]); if (!file) throw std::runtime_error("cannot open program");
        std::stringstream buffer; buffer << file.rdbuf(); IO io;
        for (int i = 2; i + 1 < argc; ++i) if (std::string(argv[i]) == "--input") io.input = argv[++i];
        Machine machine(assemble(buffer.str()), io);
        machine.run();
        std::cout << machine.io.output;
    } catch (const std::exception& e) { std::cerr << "ERROR: " << e.what() << '\n'; return 1; }
    return 0;
}
#endif
