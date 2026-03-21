#pragma once
#include <string>
#include <vector>
#include "../include/nlohmann/json.hpp"

// for convenience
using json = nlohmann::json;

namespace io
{
    /**
     * @brief Reads a JSON file and returns its contents as a json object.
     * If the file cannot be read, returns a default configuration json object.
     * @param filename The path to the JSON file to be read.
     * @return A json object containing the contents of the file,
     * or a default configuration if the file cannot be read.
     */
    json readJson(const std::string &filename);

    /**
     * @brief Returns a default configuration json object.
     * @return A json object containing the default configuration.
     */
    json defaultConfig();

    /**
     * @brief Writes a json object to a file.
     * @param filename The path to the file to be written.
     * @param j The json object to be written to the file.
     */
    void writeJson(const std::string &filename, const json &j);
}