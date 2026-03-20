#pragma once
#include <vector>
#include <string>
#include "../include/nlohmann/json.hpp"

using json = nlohmann::json;

namespace data
{
    std::vector<int> extractScores(const json &inputData);
    double computeMeanScores(const std::vector<int> &scores);
    void addPassedField(json &data, int passingScore = 60);
}