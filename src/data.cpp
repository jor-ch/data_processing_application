#include "data.h"
#include <algorithm>
#include <numeric>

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

    void addPassedField(json &data, int passingScore)
    {
        for (auto &entry : data)
        {
            if (entry.contains("score"))
                entry["passed"] = entry["score"].get<int>() >= passingScore;
        }
    }

}