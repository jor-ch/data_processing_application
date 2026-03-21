#include "data.h"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <ranges>

namespace data
{
    std::vector<int> extractScores(const json &inputData)
    {
        std::vector<int> scores;
        for (const auto &entry : inputData)
        {
            if (entry.contains("score"))
                scores.push_back(entry["score"].get<int>());
        }
        return scores;
    }

    double computeMeanScores(const std::vector<int> &scores)
    {
        if (scores.empty())
            return 0;
        double sum = std::accumulate(scores.begin(), scores.end(), 0.0);
        return sum / scores.size();
    }

    double computeStandardDeviation(const std::vector<int> &scores, double mean)
    {
        if (scores.size() < 2)
            return 0;
        double variance = 0;
        for (int score : scores)
            variance += (score - mean) * (score - mean);
        variance /= (scores.size() - 1);
        return std::sqrt(variance);
    }

    std::vector<double> adjustScores(const std::vector<int> &scores,
                                     const double rawMean,
                                     const double rawStandardDeviation,
                                     const double targetMean,
                                     const double targetStandardDeviation)
    {
        std::vector<double> adjustedScores;
        for (int score : scores)
        {
            double scaleFactor = (score - rawMean) / rawStandardDeviation;
            double adjustedScore = scaleFactor * targetStandardDeviation + targetMean;
            adjustedScores.push_back(adjustedScore);
        }
        return adjustedScores;
    }

    // this function is primarily for learning how to use C++20 ranges library. What it does is that it processes
    // the scores the same way as before, and prints the final results on the console. It does lead to
    // repeated calculations, so this function can be commented off if necessary
    void processAndPrintScores(const json &inputData, const double targetMean, const double targetStdDev)
    {
        auto scores_view = inputData | std::views::transform([](const json &entry)
                                                             { return entry["score"].get<int>(); }) |
                           std::views::filter([](int score)
                                              { return score >= 0 && score <= 100; });

        std::vector<int> scores(scores_view.begin(), scores_view.end());

        double mean = computeMeanScores(scores);
        double stdDev = computeStandardDeviation(scores, mean);

        auto results = std::views::iota(size_t{0}, scores.size()) | std::views::transform([&](size_t index)
                                                                                          {
            double scaleFactor = (scores[index] - mean) / stdDev;
            double adjustedScore = scaleFactor * targetStdDev + targetMean;
            char gradeChar = getGrade(adjustedScore, targetMean, targetStdDev);
            return std::make_tuple(inputData[index]["Index_no"].get<std::string>(), scores[index], adjustedScore, gradeChar); });

        for (const auto &&[id, rawScore, adjustedScore, grade] : results)
        {
            std::cout << "ID: " << id
                      << ", Raw Score: " << rawScore
                      << ", Adjusted Score: " << adjustedScore
                      << ", Letter Grade: " << grade
                      << std::endl;
        }
    }

    void addAdjustedScoreField(json &data, std::vector<double> &adjustedScores)
    {
        int index = 0;
        for (auto &entry : data)
        {
            if (entry.contains("score"))
                entry["adjustedScore"] = adjustedScores[index];
            index++;
        }
    }

    char getGrade(const double adjustedScore,
                  const double targetMean,
                  const double targetStandardDeviation)
    {
        double zScore = (adjustedScore - targetMean) / targetStandardDeviation;
        if (zScore >= 1.0)
            return 'A';
        else if (zScore >= 0.0)
            return 'B';
        else if (zScore >= -1.0)
            return 'C';
        else if (zScore >= -2.0)
            return 'D';
        else
            return 'F';
    }

    void addLetterGradeField(json &data, const std::vector<double> &adjustedScores, const double targetMean, const double targetStdDev)
    {
        int index = 0;
        for (auto &entry : data)
        {
            if (entry.contains("score"))
            {
                char gradeChar = getGrade(adjustedScores[index], targetMean, targetStdDev);
                entry["letterGrade"] = std::string(1, gradeChar); // have to do this because JSON file displays char in ASCII code, so we need to convert it to string first
            }
            index++;
        }
    }
}