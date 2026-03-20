#pragma once
#include <vector>
#include <string>
#include "../include/nlohmann/json.hpp"

using json = nlohmann::json;

namespace data
{
    std::vector<int> extractScores(const json &inputData);
    double computeMeanScores(const std::vector<int> &scores);
    double computeStandardDeviation(const std::vector<int> &scores, double mean);
    void addPassedField(json &data, int passingScore = 60);
}