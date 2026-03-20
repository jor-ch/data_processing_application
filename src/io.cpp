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

    json defaultConfig()
    {
        return json::array({{{"Index_no", "1"}, {"score", 85}},
                            {{"Index_no", "2"}, {"score", 92}},
                            {{"Index_no", "3"}, {"score", 75}},
                            {{"Index_no", "4"}, {"score", 87}},
                            {{"Index_no", "5"}, {"score", 65}},
                            {{"Index_no", "6"}, {"score", 78}}});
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