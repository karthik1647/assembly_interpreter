#include "cpu.hpp"
#include <iostream>
#include <iomanip>
#include <cctype>

VirtualCPU::VirtualCPU() {
    // Initialize standard registers to default 0
    registers["EAX"] = 0;
    registers["EBX"] = 0;
    registers["ECX"] = 0;
    registers["EDX"] = 0;
    
    program_counter = 0;
    zero_flag = false;
    sign_flag = false;
}

void VirtualCPU::loadProgram(const std::vector<Instruction>& program) {
    memory = program;
    program_counter = 0; // Reset execution pointer for new binary
}

// Determines if an operand is a string register name or a base-10 digit
int VirtualCPU::getOperandValue(const std::string& op) {
    if (op.empty()) return 0;
    
    // If first character is a digit or a minus sign, treat it as an integer literal
    if (std::isdigit(op[0]) || op[0] == '-') {
        return std::stoi(op);
    }
    
    // Otherwise, treat it as a register lookup
    if (registers.find(op) != registers.end()) {
        return registers[op];
    }
    
    // Fallback or warning case for unrecognized operand structures
    return 0;
}

void VirtualCPU::updateFlags(int result) {
    zero_flag = (result == 0);
    sign_flag = (result < 0);
}

bool VirtualCPU::executeNext() {
    // Bounds check to ensure execution doesn't overflow instruction memory
    if (program_counter < 0 || program_counter >= static_cast<int>(memory.size())) {
        return false;
    }

    // Fetch
    Instruction inst = memory[program_counter];
    
    // Decode & Execute
    if (inst.opCode == "MOV") {
        int val = getOperandValue(inst.operand2);
        registers[inst.operand1] = val;
        program_counter++;
    } 
    else if (inst.opCode == "ADD") {
        int val = getOperandValue(inst.operand2);
        registers[inst.operand1] += val;
        updateFlags(registers[inst.operand1]);
        program_counter++;
    } 
    else if (inst.opCode == "SUB") {
        int val = getOperandValue(inst.operand2);
        registers[inst.operand1] -= val;
        updateFlags(registers[inst.operand1]);
        program_counter++;
    } 
    else if (inst.opCode == "MUL") {
        int val = getOperandValue(inst.operand2);
        registers[inst.operand1] *= val;
        updateFlags(registers[inst.operand1]);
        program_counter++;
    } 
    else if (inst.opCode == "DIV") {
        int val = getOperandValue(inst.operand2);
        if (val == 0) {
            std::cerr << "Runtime Exception: Division by Zero at instruction index " << program_counter << std::endl;
            return false; // Terminate execution safely instead of binary crash
        }
        registers[inst.operand1] /= val;
        updateFlags(registers[inst.operand1]);
        program_counter++;
    }
    else {
        // Unknown opcode fallback
        std::cerr << "Runtime Error: Unrecognized opcode '" << inst.opCode << "' at index " << program_counter << std::endl;
        return false;
    }

    return true;
}

void VirtualCPU::run() {
    while (executeNext()) {
        // Keeps executing sequentially until execution terminates or crashes
    }
}

void VirtualCPU::dumpState() {
    std::cout << "\n================= CPU STATE =================" << std::endl;
    std::cout << " Registers: " 
              << " EAX: " << std::setw(4) << registers["EAX"] << " |"
              << " EBX: " << std::setw(4) << registers["EBX"] << " |"
              << " ECX: " << std::setw(4) << registers["ECX"] << " |"
              << " EDX: " << std::setw(4) << registers["EDX"] << std::endl;
    std::cout << " Flags:     " 
              << " ZF: " << (zero_flag ? "1" : "0") << " |"
              << " SF: " << (sign_flag ? "1" : "0") << " |"
              << " PC: " << program_counter << std::endl;
    std::cout << "=============================================\n" << std::endl;
}