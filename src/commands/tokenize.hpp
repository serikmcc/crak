#pragma once
#include <sstream>
#include <string>
#include <vector>


inline std::vector<std::string> tokenize(const std::string& line)
{
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string word;

    while (iss >> word) tokens.push_back(word);
    return tokens;
}
