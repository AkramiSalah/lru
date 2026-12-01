#pragma once
#include <vector>
#include <iostream>
#include <string>
#include <optional>

class Reader{
public:
    explicit Reader(std::istream& is = std::cin);
    std::optional<std::vector<std::string>> readCommand();
private:
    std::istream& m_inStream;
};