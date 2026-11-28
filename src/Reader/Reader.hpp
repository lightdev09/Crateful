#pragma once
#include <filesystem>
namespace fs = std::filesystem;
#include <string>
struct Reader
{
    static std::string Read(fs::path filepath);
};