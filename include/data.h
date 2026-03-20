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

    // adjustScores function is to adjust all the scores to a new scale based on mean and
    // standard deviation, similar to a bell-curve adjustment
    std::vector<double> adjustScores(const std::vector<int> &scores,
                                     const double rawMean,
                                     const double rawStandardDeviation,
                                     const double targetMean,
                                     const double targetStandardDeviation);
    void addAdjustedScoreField(json &data, std::vector<double> &adjustedScores);
}