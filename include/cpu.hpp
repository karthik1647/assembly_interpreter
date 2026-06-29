#ifndef CPU_HPP
#define CPU_HPP

#include <string>
#include <unordered_map>
#include <vector>

// Structure representing a parsed assembly instruction
struct Instruction {
    std::string opCode;   // e.g., "MOV", "ADD", "SUB", "JMP"
    std::string operand1; // Target register or label destination
    std::string operand2; // Source register or immediate integer value
};

class VirtualCPU {
public:
    // Core hardware state
    std::unordered_map<std::string, int> registers;
    std::vector<Instruction> memory;
    int program_counter;
    
    // Status Flags for conditional branching
    bool zero_flag;
    bool sign_flag;

    // Lifecycle methods
    VirtualCPU();
    void loadProgram(const std::vector<Instruction>& program);
    bool executeNext(); // Executes one instruction; returns false if program ends
    void run();         // Runs the full program until completion
    void dumpState();   // Prints current register and flag configurations to CLI

private:
    // Helper to evaluate if an operand is an immediate constant or a register name
    int getOperandValue(const std::string& op);
    
    // Helper to dynamically update status flags after arithmetic operations
    void updateFlags(int result);
};

#endif