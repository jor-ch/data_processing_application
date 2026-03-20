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
    json inputData = io::readJson(dataPath);

    // Extract scores
    std::vector<int> scores = data::extractScores(inputData);

    // Compute statistics
    double mean = data::computeMeanScores(scores);
    double stdDev = data::computeStandardDeviation(scores, mean);

    std::cout << "Mean score: " << mean << std::endl;
    std::cout << "Standard deviation: " << stdDev << std::endl;

    // Add "passed" field
    data::addPassedField(inputData);

    // Write updated JSON
    std::string outputName = "data/processed_data.json";
    io::writeJson(directoryLocation + outputName, inputData);

    return 0;
}