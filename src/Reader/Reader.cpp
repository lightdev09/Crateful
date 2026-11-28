#include "Reader.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

std::string Reader::Read(fs::path filepath)
{
    if (!fs::exists(filepath)) {
        std::cerr<<"File Doesnot exsts\n";
        return {};
    }
    if (!fs::is_regular_file(filepath)) {
        std::cerr<<"File is not regular\n";
        return {};
    }

    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr<<"Unable to open the file\n";
        return {};
    }
    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}