#pragma once
#include <vector>
#include <string>
#include "../include/nlohmann/json.hpp"

using json = nlohmann::json;

namespace data
{
    /** @brief Extracts scores from the input JSON data and returns them as a vector of integers.
     * @param inputData The input JSON data containing the scores.
     * @return A vector of integers representing the scores exctracted from the input JSON
     * data. If an entry in the JSON data does not contain a "score" field, it will be
     * skipped. If the input JSON data is empty or does not contain any valid "score" fields,
     * the returned vector will be empty.
     */
    std::vector<int> extractScores(const json &inputData);

    /// @brief Computes the mean scores from the given vector of scores.
    /// @param scores The vector of scores.
    /// @return The mean score. If the input vector is empty, returns 0.
    double computeMeanScores(const std::vector<int> &scores);

    /// @brief Computes the standard deviation of the scores based on the provided mean.
    /// @param scores The vector of scores.
    /// @param mean The mean score used for standard deviation calculation.
    /// @return The standard deviation of the scores. If there are fewer than 2 scores, returns 0.
    double computeStandardDeviation(const std::vector<int> &scores, double mean);

    /** @brief Adjusts the scores based on the provided raw mean, raw standard deviation, target mean, and target standard deviation.
     * @param scores The vector of original scores to be adjusted.
     * @param rawMean The mean of the original scores.
     * @param rawStandardDeviation The standard deviation of the original scores.
     * @param targetMean The desired mean for the adjusted scores.
     * @param targetStandardDeviation The desired standard deviation for the adjusted scores.
     * @return A vector of adjusted scores as doubles. Each score is adjusted using the formula
     *         adjustedScore = ((score - rawMean) / rawStandardDeviation) * targetStandardDeviation + targetMean.
     */
    std::vector<double> adjustScores(const std::vector<int> &scores,
                                     const double rawMean,
                                     const double rawStandardDeviation,
                                     const double targetMean,
                                     const double targetStandardDeviation);

    /** @brief Processes the input JSON data, adjusts the scores, and prints the results.
     * @param inputData The input JSON data containing the scores.
     * @param targetMean The desired mean for the adjusted scores.
     * @param targetStdDev The desired standard deviation for the adjusted scores.
     */
    void processAndPrintScores(const json &inputData, const double targetMean, const double targetStdDev);

    /**
     * @brief Gets the letter grade corresponding to the adjusted score based on the
     * target mean and target standard deviation.
     * @param adjustedScore The adjusted score for which the letter grade is to be determined.
     * @param targetMean The target mean used for determining the letter grade.
     * @param targetStandardDeviation The target standard deviation used for determining the letter grade.
     * @return A character representing the letter grade ('A', 'B', 'C', 'D', or 'F') based on the z-score of the adjusted score.
     */
    char getGrade(const double adjustedScore,
                  const double targetMean,
                  const double targetStandardDeviation);

    /**
     * @brief Adds a new field "adjustedScore" to each entry in the JSON data with the corresponding adjusted score.
     * @param data The JSON data to which the adjusted scores will be added. Each entry
     * should contain a "score" field for the function to work correctly.
     * @param adjustedScores A vector of adjusted scores that correspond to each entry in the JSON
     * data. The size of this vector should match the number of entries in the JSON data that contain a "score" field.
     * If an entry does not contain a "score" field, the function will skip adding the "adjustedScore" field for that entry.
     * If the size of the adjustedScores vector does not match the number of entries with "score" fields, the function may exhibit undefined behavior.
     */
    void addAdjustedScoreField(json &data, std::vector<double> &adjustedScores);

    /**
     * @brief Adds a new field "letterGrade" to each entry in the JSON data with the corresponding letter grade.
     * @param data The JSON data to which the letter grades will be added.
     * @param adjustedScores A vector of adjusted scores that correspond to each entry in the JSON data.
     * @param targetMean The target mean used for determining the letter grade.
     * @param targetStdDev The target standard deviation used for determining the letter grade.
     */
    void addLetterGradeField(json &data, const std::vector<double> &adjustedScores,
                             const double targetMean, const double targetStdDev);
}