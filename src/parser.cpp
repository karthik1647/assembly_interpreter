#include "parser.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

// Helper to remove leading/trailing whitespaces
std::string Parser::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Helper to strip everything after a semicolon ';'
void Parser::removeComments(std::string& line) {
    size_t commentPos = line.find(';');
    if (commentPos != std::string::npos) {
        line = line.substr(0, commentPos);
    }
}

std::vector<Instruction> Parser::parseFile(const std::string& filename) {
    std::vector<Instruction> program;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return program;
    }

    std::string line;
    std::vector<std::string> cleanLines;

    // --- PASS 1: Find Labels and Clean Lines ---
    int instructionIndex = 0;
    while (std::getline(file, line)) {
        removeComments(line);
        line = trim(line);

        if (line.empty()) continue; // Skip blank lines

        // Check if this line is a label (ends with a colon)
        if (line.back() == ':') {
            std::string labelName = line.substr(0, line.size() - 1);
            labelMap[labelName] = instructionIndex; // Map label to next instruction index
        } else {
            cleanLines.push_back(line);
            instructionIndex++; // Only increment for actual executable instructions
        }
    }

    // --- PASS 2: Tokenize Instructions & Operands ---
    for (const auto& cleanLine : cleanLines) {
        std::stringstream ss(cleanLine);
        std::string opCode, op1, op2;

        ss >> opCode; // First word is always the operation (MOV, ADD, etc.)

        // Read operands if they exist
        if (ss >> op1) {
            // Remove trailing commas if present (e.g., "EAX," -> "EAX")
            if (op1.back() == ',') op1.pop_back();
        }
        
        ss >> op2; // Read second operand (optional, e.g., JMP doesn't have one)

        program.push_back({opCode, op1, op2});
    }

    return program;
}