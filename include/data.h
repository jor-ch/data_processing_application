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

    void processAndPrintScores(const json &inputData, const double targetMean, const double targetStdDev);

    // after adjusting score, use the adjusted score with the target mean and standard deviation
    // to calculate the student's letter grade
    char getGrade(const double adjustedScore,
                  const double targetMean,
                  const double targetStandardDeviation);
    void addAdjustedScoreField(json &data, std::vector<double> &adjustedScores);
    void addLetterGradeField(json &data, const std::vector<double> &adjustedScores,
                             const double targetMean, const double targetStdDev);
}