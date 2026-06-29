#ifndef CPU_HPP
#define CPU_HPP

#include <string>
#include <unordered_map>
#include <vector>

struct Instruction {
    std::string opCode;
    std::string operand1;
    std::string operand2;
};

class VirtualCPU {
public:
    std::unordered_map<std::string, int> registers;
    std::vector<Instruction> memory;
    int program_counter = 0;
    bool zero_flag = false;

    VirtualCPU();
    void executeNext();
};

#endif