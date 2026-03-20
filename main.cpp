#include "io.h"
#include "data.h"
#include <iostream>
#include <string>

int main()
{
    // since .exe is in build, we need to go back one directory first
    std::string directoryLocation = "../";
    std::string dataPath = directoryLocation + "data/data.json";
    // Read JSON dataset
    json scoresData = io::readJson(dataPath);

    // Extract scores
    std::vector<int> scores = data::extractScores(scoresData);

    // Compute statistics
    double mean = data::computeMeanScores(scores);
    double stdDev = data::computeStandardDeviation(scores, mean);

    std::cout << "Mean score: " << mean << std::endl;
    std::cout << "Standard deviation: " << stdDev << std::endl;

    double targetMean = 75.0, targetStdDev = 10.0;
    std::vector<double> adjustedScores = data::adjustScores(scores, mean, stdDev, targetMean, targetStdDev);

    // Add adjusted score field
    data::addAdjustedScoreField(scoresData, adjustedScores);

    // add letter grade field
    data::addLetterGradeField(scoresData, adjustedScores, targetMean, targetStdDev);

    // Write updated JSON
    std::string outputName = "data/processed_data.json";
    io::writeJson(directoryLocation + outputName, scoresData);

    return 0;
}