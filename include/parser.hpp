#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include "cpu.hpp"

class Parser {
public:
    // Tracks labels and their target instruction index (e.g., {"loop_start", 4})
    std::unordered_map<std::string, int> labelMap;

    // Reads a file and returns a list of clean, structured instructions
    std::vector<Instruction> parseFile(const std::string& filename);

private:
    // Helper tools to clean up raw text strings
    std::string trim(const std::string& str);
    void removeComments(std::string& line);
};

#endif