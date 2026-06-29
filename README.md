# ⚡ Virtual Assembly Language Interpreter (C++)

A custom, robust virtual CPU and assembly language interpreter written from scratch in modern C++17. This engine simulates a register-based computer architecture equipped with byte-addressable system RAM, hardware status flags, conditional branching, and a two-pass parser capable of resolving forward-referenced execution labels.

---

## 🏛️ System Architecture

The interpreter bridges the gap between raw text instructions and simulated hardware execution through a structured four-stage pipeline:

```text
       +-------------------------------------------------------+
       |                  ASSEMBLY SOURCE (.asm)               |
       +-------------------------------------------------------+
                                   |
                                   v
       +-------------------------------------------------------+
       |                  TWO-PASS LEXER & PARSER              |
       |  Pass 1: Maps loop targets & strips comments/commas   |
       |  Pass 2: Tokenizes Opcodes and Operands               |
       +-------------------------------------------------------+
                                   |
                                   v
       +-------------------------------------------------------+
       |                   VIRTUAL CPU CORE                    |
       |  +---------------------+     +---------------------+  |
       |  |    Register File    |     |   4KB System RAM    |  |
       |  |  [EAX] [EBX] [ECX]  |<--->|  [0x00] ... [0xFF]  |  |
       |  +---------------------+     +---------------------+  |
       |             ^                           ^             |
       |             +-------------+-------------+             |
       |                           |                           |
       |                           v                           |
       |              +-------------------------+              |
       |              |  ALU & Status Flags     |              |
       |              |  [Zero Flag] [Sign Flag]|              |
       |              +-------------------------+              |
       +-------------------------------------------------------+