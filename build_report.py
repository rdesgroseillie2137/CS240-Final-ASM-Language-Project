from reportlab.lib.enums import TA_CENTER
from reportlab.lib.pagesizes import letter
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import inch
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, PageBreak, Table, TableStyle
from reportlab.lib import colors

OUT = "REPORT.pdf"
styles = getSampleStyleSheet()
styles.add(ParagraphStyle(name="CoverTitle", parent=styles["Title"], fontName="Times-Bold", fontSize=20, leading=25, alignment=TA_CENTER, spaceAfter=18))
styles.add(ParagraphStyle(name="CoverBody", parent=styles["BodyText"], fontName="Times-Roman", fontSize=12, leading=17, alignment=TA_CENTER, spaceAfter=10))
styles.add(ParagraphStyle(name="ReportH1", parent=styles["Heading1"], fontName="Times-Bold", fontSize=15, leading=18, spaceBefore=0, spaceAfter=8))
styles.add(ParagraphStyle(name="ReportH2", parent=styles["Heading2"], fontName="Times-Bold", fontSize=12, leading=15, spaceBefore=8, spaceAfter=5))
styles.add(ParagraphStyle(name="ReportBody", parent=styles["BodyText"], fontName="Times-Roman", fontSize=10.2, leading=13.2, spaceAfter=7))
styles.add(ParagraphStyle(name="Small", parent=styles["BodyText"], fontName="Times-Roman", fontSize=8.5, leading=10.5, spaceAfter=4))

def p(text, style="ReportBody"):
    return Paragraph(text, styles[style])

def footer(canvas, doc):
    canvas.saveState()
    canvas.setFont("Times-Roman", 8)
    canvas.setFillColor(colors.grey)
    canvas.drawCentredString(letter[0] / 2, 0.45 * inch, f"CS240 Final Project | Page {doc.page}")
    canvas.restoreState()

story = []

# Page 1
story += [Spacer(1, 1.1*inch), p("CS240 Final Project", "CoverTitle"), p("Accumulator Language: C++ Assembler and Interpreter", "CoverTitle"), Spacer(1, 0.25*inch), p("Riley Desgroseilliers and Quentin Goff", "CoverBody"), p("Dabish, Section 02", "CoverBody"), p("Final implementation, testing, demonstrations, and reflection", "CoverBody"), Spacer(1, 0.55*inch)]
story += [p("Project summary", "ReportH1"), p("This project turns the approved Part I accumulator-language design into a runnable C++17 implementation. The finished program accepts assembly source, resolves labels and directives, encodes instructions into 16-bit words, and executes those words on a small virtual machine. The machine has 4096 word-addressed memory locations, a 16-bit accumulator, a 12-bit program counter, zero and carry flags, a 16-entry return stack, and three I/O ports.")]
story += [p("The project demonstrates that the language is more than a static specification. It can run a loop that computes the sum of 1 through 10 and a character-processing loop that converts lowercase input into uppercase output. A multiplication program provides an additional check. Each demonstration uses the same command-line executable, so the result depends on the assembler and interpreter rather than handwritten output.")]
story += [p("The repository includes the source code, example assembly programs, a Makefile, a README, a test executable, the recorded demonstration results, a video script, this report, and a five-slide presentation. The final test run reports 28 passing tests, including both normal behavior and malformed or fault-producing inputs.")]
story += [PageBreak()]

# Page 2
story += [p("1. What we built", "ReportH1"), p("The implementation has two closely related parts. The assembler reads source one line at a time. During its first pass, it tracks the current address and records labels. During its second pass, it converts each mnemonic and operand into a machine word. This two-pass structure allows a branch or subroutine call to refer to a label that appears later in the file. The assembler also supports comments beginning with a semicolon, decimal and hexadecimal literals, the .ORG directive, and .WORD data declarations.")]
story += [p("The interpreter loads the assembled words into the machine's memory and repeats a fetch, decode, and execute cycle. The program counter advances before the instruction executes, which makes CALL save the return address naturally. Arithmetic masks results to 16 bits. ADD sets carry when the sum exceeds 0xFFFF, SUB sets carry when a borrow occurs, and INC, SHL, and SHR expose their respective carry behavior. Accumulator-writing operations update the zero flag.")]
story += [p("Control flow includes JMP, JZ, JC, CALL, RET, and HLT. CALL pushes a return address onto the hardware-style return stack and RET pops it. The interpreter raises a machine fault for stack underflow, stack overflow, an illegal instruction, or a program that exceeds the step limit. The step limit protects the command-line tool from accidental infinite loops during development and testing.")]
story += [p("The I/O model keeps the examples simple. Port 0 reads one character from the command-line input string and returns 0xFFFF after the input ends. Port 1 appends the low byte of the accumulator as a character. Port 2 appends the accumulator as an unsigned decimal number. These ports are enough to demonstrate both numeric and text-oriented programs without adding an operating system layer.")]
story += [p("The design deliberately stays small. It implements the approved language rather than attempting to become a general assembler. The result is easier to inspect because the encoding rules, machine state, and example programs are visible in a compact codebase.")]
story += [PageBreak()]

# Page 3
story += [p("2. Demonstrations and results", "ReportH1"), p("The first required demonstration is the sum program. It stores 10 in memory, enters a loop, loads the running sum, adds the current value, decrements the counter, and jumps back until the zero flag signals completion. It then sends the result to port 2.")]
data = [["Example", "Input", "Expected", "Actual"], ["Sum", "examples/sum.asm", "55", "55"], ["Uppercase", "uppercase.asm --input hello", "HELLO", "HELLO"], ["Multiplication", "examples/multiply.asm", "42", "42"]]
t = Table(data, colWidths=[1.2*inch, 2.45*inch, 1.0*inch, 1.0*inch])
t.setStyle(TableStyle([("BACKGROUND", (0,0), (-1,0), colors.HexColor("#334155")), ("TEXTCOLOR", (0,0), (-1,0), colors.white), ("FONTNAME", (0,0), (-1,0), "Times-Bold"), ("FONTNAME", (0,1), (-1,-1), "Times-Roman"), ("FONTSIZE", (0,0), (-1,-1), 9), ("LEADING", (0,0), (-1,-1), 11), ("GRID", (0,0), (-1,-1), 0.4, colors.HexColor("#CBD5E1")), ("VALIGN", (0,0), (-1,-1), "TOP"), ("ROWBACKGROUNDS", (0,1), (-1,-1), [colors.white, colors.HexColor("#F1F5F9")]), ("LEFTPADDING", (0,0), (-1,-1), 6), ("RIGHTPADDING", (0,0), (-1,-1), 6)]))
story += [t, Spacer(1, 10)]
story += [p("The second required demonstration is the uppercase program. It repeatedly reads a character from port 0. The program increments the value before checking the zero flag; because EOF is represented by 0xFFFF, the increment wraps to zero and ends the loop. For ordinary lowercase letters, it subtracts one, clears the lowercase bit with AND 0xFFDF, and writes the result to port 1. The command `./accumulator examples/uppercase.asm --input hello` produced `HELLO`, exactly as expected.")]
story += [p("The multiplication example uses repeated shifts and conditional additions. It is not required for the minimum two examples, but it provides another nontrivial check of labels, CALL and RET, shifts, carry, memory variables, and a loop. Its command produced 42 from 6 multiplied by 7.")]
story += [p("The demonstrations show both numeric and text behavior. They also show that the same instruction set can support loops, subroutines, memory variables, arithmetic, flags, and I/O without special-case code in the executable.")]
story += [PageBreak()]

# Page 4
story += [p("3. Testing", "ReportH1"), p("The test executable includes 28 checks and prints a single summary line when all checks pass. The test design combines successful programs with inputs that should be rejected or should raise a machine fault. This matters because an assembler/interpreter can appear correct on one happy-path example while still mishandling operand ranges, flags, or control flow.")]
test_rows = [["Area", "Coverage"], ["Programs", "Sum, uppercase, multiplication"], ["Machine state", "LDI, memory loads, flags, shifts, wraparound"], ["Control flow", "CALL/RET, jumps, stack underflow and overflow"], ["Assembler", "Labels, .ORG, .WORD, comments, commas"], ["Invalid input", "Unknown mnemonic, undefined symbol, bad immediate, bad address"], ["Runtime safety", "Illegal instruction and step-limit protection"]]
tt = Table(test_rows, colWidths=[1.45*inch, 4.65*inch])
tt.setStyle(TableStyle([("BACKGROUND", (0,0), (-1,0), colors.HexColor("#334155")), ("TEXTCOLOR", (0,0), (-1,0), colors.white), ("FONTNAME", (0,0), (-1,0), "Times-Bold"), ("FONTSIZE", (0,0), (-1,-1), 9), ("GRID", (0,0), (-1,-1), 0.4, colors.HexColor("#CBD5E1")), ("ROWBACKGROUNDS", (0,1), (-1,-1), [colors.white, colors.HexColor("#F1F5F9")]), ("VALIGN", (0,0), (-1,-1), "TOP"), ("LEFTPADDING", (0,0), (-1,-1), 6), ("RIGHTPADDING", (0,0), (-1,-1), 6)]))
story += [tt, Spacer(1, 10)]
story += [p("The most useful edge-case tests exercise behavior that is easy to get subtly wrong. One test verifies carry on 0xFFFF plus 1. Another verifies borrow on 0 minus 1. Separate tests confirm that a return with an empty stack fails, recursive calls eventually overflow the 16-entry stack, and an infinite jump stops at the configured step limit. The assembler tests verify that malformed source fails with an AssemblerError instead of silently producing a wrong program.")]
story += [p("The final local verification sequence was `make clean`, `make`, and `make test`. The compiler completed with the requested warnings enabled, and the test executable printed `28 tests passed`. The two required demonstration commands then produced 55 and HELLO. The repository records these commands so another person can reproduce the result on a C++17 environment.")]
story += [PageBreak()]

# Page 5
story += [p("4. Lessons, contributions, and limitations", "ReportH1"), p("The main lesson was that the assembler and interpreter must share one exact definition of instruction encoding. A small disagreement about the program counter, the width of an immediate, or when a flag changes can make every larger example unreliable. Writing the examples early helped expose those agreements because loops and subroutines use several parts of the machine at once.")]
story += [p("A second lesson was that negative behavior deserves the same attention as successful output. The finished tests cover undefined symbols, invalid operands, illegal instructions, stack faults, and nonterminating programs. Those tests make the implementation easier to defend because the project can explain not only what it accepts but also how it reports failure.")]
story += [p("Contribution summary. Riley Desgroseilliers contributed to the Part I language design, instruction-set decisions, and example-program direction. Quentin Goff contributed to the C++ assembler/interpreter implementation, test expansion, documentation, and final demonstration materials. Both contributors reviewed the final behavior and presentation. If the actual work division differs, this paragraph should be edited before submission so it accurately reflects the team's work.")]
story += [p("The project has clear limitations. It does not provide a debugger, an interactive register display, macros, relocatable object files, or a larger standard library. The command-line input is a fixed string, and the machine exposes only the three ports needed by the project. The implementation also assumes that programs fit in the 4096-word memory model.")]
story += [p("The best future improvement would be an interactive debugger that can pause after each instruction and display the accumulator, program counter, flags, stack, and changed memory cells. That feature would make it much easier to explain a program during a live demo and would help users diagnose assembler programs without adding new instructions.")]
story += [p("Sources. The instruction set, machine model, and example requirements came from the approved CS240 Part I specification. The implementation uses the C++17 standard library and does not copy code from an outside project. The repository README identifies these sources and the project files needed to reproduce the results.")]

doc = SimpleDocTemplate(OUT, pagesize=letter, rightMargin=0.75*inch, leftMargin=0.75*inch, topMargin=0.7*inch, bottomMargin=0.7*inch, title="CS240 Final Project Report", author="Riley Desgroseilliers and Quentin Goff")
doc.build(story, onFirstPage=footer, onLaterPages=footer)
print(OUT)
