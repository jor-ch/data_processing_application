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
}