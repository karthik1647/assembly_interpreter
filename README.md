# Virtual Assembly Language Interpreter (C++)

A register-based virtual CPU and custom assembly language interpreter, built from scratch in C++17. The engine simulates a complete fetch-decode-execute pipeline with byte-addressable RAM, hardware status flags, pointer dereferencing, conditional branching, and an 18-case unit test suite — no external dependencies.

---

## Architecture

```
  Assembly Source (.asm)
          │
          ▼
  ┌───────────────────────────────────┐
  │          Two-Pass Parser          │
  │  Pass 1: Label resolution         │
  │  Pass 2: Opcode/operand tokenizer │
  └───────────────────────────────────┘
          │
          ▼
  ┌─────────────────────────────────────────────────┐
  │                Virtual CPU Core                 │
  │                                                 │
  │   Register File          4KB System RAM         │
  │   EAX  EBX  ECX  EDX    [0x000] ... [0xFFF]    │
  │         │                       │               │
  │         └──────────┬────────────┘               │
  │                    ▼                            │
  │            ALU & Status Flags                   │
  │            Zero Flag (ZF)  Sign Flag (SF)       │
  └─────────────────────────────────────────────────┘
```

**Parser** performs two passes over the source file. Pass 1 strips comments and maps every label to its target instruction index, enabling forward references. Pass 2 tokenizes each line into a structured `Instruction` (opcode + up to two operands).

**VirtualCPU** runs the fetch-decode-execute loop. Each call to `executeNext()` fetches one instruction, decodes it via opcode dispatch, and updates registers, RAM, the program counter, and status flags accordingly.

---

## Instruction Set

| Category      | Opcodes                                  | Notes                                         |
|---------------|------------------------------------------|-----------------------------------------------|
| Data Transfer | `MOV dst, src`                           | Register ↔ register, immediate, or RAM        |
| Arithmetic    | `ADD`, `SUB`, `MUL`, `DIV`, `MOD`        | All update ZF/SF; DIV/MOD trap on zero        |
| Shorthand     | `INC reg`, `DEC reg`                     | In-place increment / decrement                |
| Comparison    | `CMP op1, op2`                           | Sets flags from `op1 − op2`; no write-back    |
| Branching     | `JMP`, `JE`/`JZ`, `JNE`/`JNZ`           | Unconditional and equality jumps              |
|               | `JG`, `JL`, `JGE`, `JLE`                | Signed relational jumps via ZF + SF           |
| I/O           | `PRINT reg`                              | Prints register name and current value        |
| Control       | `HLT`                                    | Halts execution cleanly                       |

Memory operands use bracket notation — `[10]` for a direct address, `[EBX]` for register-indirect (pointer) access. Either can appear as source or destination in any arithmetic or transfer instruction.

Comments start with `;` and are stripped during Pass 1. Commas between operands are optional.

---

## Building

Requires a C++17 compiler and CMake ≥ 3.15.

```bash
git clone https://github.com/<your-username>/assembly_interpreter.git
cd assembly_interpreter
mkdir build && cd build
cmake ..
make
```

Alternatively, compile directly with GCC:

```bash
g++ -std=c++17 -Iinclude src/main.cpp src/cpu.cpp src/parser.cpp tests/test_main.cpp -o AsmInterpreter
```

---

## Usage

```bash
# Run an assembly program
./AsmInterpreter path/to/program.asm

# Single-step debugger — dumps full CPU state after every instruction
./AsmInterpreter path/to/program.asm --step

# Run the built-in unit test suite (18 tests, no external framework)
./AsmInterpreter --test
```

---

## Example Program

```asm
; Sum an array stored in RAM, then classify the result

MOV [10], 50        ; store array at addresses 10, 11, 12
MOV [11], 25
MOV [12], 100

MOV EBX, 10         ; base pointer
MOV ECX, 3          ; loop counter
MOV EAX, 0          ; accumulator

loop_start:
    ADD EAX, [EBX]  ; dereference pointer, accumulate
    INC EBX         ; advance pointer
    DEC ECX
    JNZ loop_start  ; repeat until counter hits 0

PRINT EAX           ; EAX = 175

CMP EAX, 100
JG  large_branch
    MOV EDX, 0
    JMP done
large_branch:
    MOV EDX, 1
done:
PRINT EDX           ; EDX = 1  (sum > 100)
```

Output:
```
[OUT] EAX = 175
[OUT] EDX = 1
```

---

## Project Structure

```
assembly_interpreter/
├── include/
│   ├── cpu.hpp          # VirtualCPU class and Instruction struct
│   └── parser.hpp       # Parser class
├── src/
│   ├── cpu.cpp          # Fetch-decode-execute loop, ALU, flag logic
│   ├── parser.cpp       # Two-pass lexer/parser
│   └── main.cpp         # CLI entry point (run / step / test modes)
├── tests/
│   └── test_main.cpp    # 18 unit tests, no external dependencies
├── test.asm             # Demo program
└── CMakeLists.txt
```

---

## Skills Demonstrated

- **C++17** — STL containers (`unordered_map`, `vector`), range-checked memory access, structured types
- **Data Structures** — hash maps for O(1) label and register lookup; contiguous vector for RAM simulation
- **Algorithms** — two-pass parsing for forward-reference resolution; opcode dispatch loop
- **OOP** — `VirtualCPU` and `Parser` encapsulate state and behaviour with clean public/private separation
- **Systems programming** — program counter manipulation, status flag logic, pointer dereferencing, segfault detection
- **Testing** — 18 assertion-based unit tests covering every opcode, flag condition, and memory access pattern
- **Build tooling** — CMake with `-Wall -Wextra -Wpedantic` warning flags