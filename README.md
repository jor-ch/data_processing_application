# data_processing_application

A C++20 application that reads candidate scores from a JSON file, adjusts them to a target mean and standard deviation, calculates grades based on z-scores, and outputs the results both in the console and a new JSON file.

---

## Features

- Reads input JSON file containing candidate scores.
- Calculates mean and standard deviation of scores.
- Adjusts scores to a target mean (75) and standard deviation (10).
- Assigns grades based on the z-score of the adjusted scores.
- Prints results using C++20 ranges library.
- Outputs a new JSON file with adjusted scores and grades.

---

## Project Structure

data_processing_application/
├── CMakeLists.txt # CMake build configuration
├── main.cpp # Main program entry point
├── data/ # Contains input data files
│ └── data.json # Sample input JSON file
├── include/ # Header files
│ ├── data.h # Data processing declarations
│ ├── io.h # Input/output declarations
│ └── nlohmann/json.hpp # Third-party JSON library
├── src/ # Source files
│ ├── data.cpp # Data processing implementation
│ └── io.cpp # Input/output implementation
└── README.md # Project documentation

---

## Installation

### Requirements
- C++20 compatible compiler
- CMake >= 3.16

## Usage
Place your input JSON file in the data/ folder. Then change the file name to your JSON file name in main.cpp, dataPath variable.

## How it works
1. Reads the JSON file and extracts scores.
2. Computes the mean and standard deviation of the original scores.
3. Adjusts each score to the target mean (75) and target standard deviation (10) using:

adjusted_score = ((original_score - mean) / stddev) * target_stddev + target_mean

4. Calculates z-score of each adjusted score.
5. Assigns grade based on z-score thresholds.
6. Outputs results to console and a new JSON file.

## Third-Party Libraries

This project uses the following third-party libraries:

- [nlohmann/json](https://github.com/nlohmann/json) - MIT License
  JSON library for C++ used for reading and writing JSON files.
  License file: "third_party/nlohmann/LICENSE
