#include <iostream>
#include "cpu.hpp"

int main() {
    std::cout << "--- Assembly Interpreter CLI v1.0 ---" << std::endl;
    // Initial test to ensure structures load
    VirtualCPU cpu;
    std::cout << "CPU initialized. Program Counter: " << cpu.program_counter << std::endl;
    return 0;