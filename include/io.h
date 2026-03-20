#pragma once
#include <string>
#include <vector>
#include "../include/nlohmann/json.hpp"

// for convenience
using json = nlohmann::json;

namespace io
{
    json readJson(const std::string &filename);
    json defaultConfig();
    void writeJson(const std::string &filename, const json &j);
}