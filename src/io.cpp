#include "io.h"
#include <fstream>
#include <iostream>

namespace io
{

    json readJson(const std::string &filename)
    {
        std::ifstream file(filename);
        if (!file)
        {
            std::cerr << "Failed to open file: " << filename << std::endl;

            return json(); // empty JSON
        }
        json inputData;
        file >> inputData;
        return inputData;
    }
    void writeJson(const std::string &filename, const json &outputData)
    {
        std::ofstream file(filename);
        if (!file)
        {
            std::cerr << "Failed to write file: " << filename << std::endl;
            return;
        }
        file << outputData.dump(4); // 4-space indentation for readability
    }
}