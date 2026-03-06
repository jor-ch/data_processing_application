cmake_minimum_required(VERSION 3.16)
project(data_processing_application)
set(CMAKE_CXX_STANDARD 17)

set(SOURCES
main.cpp
#anagram_checker.cpp
)

set(HEADERS
#includes/utilities.h
)

add_executable(data_processing_application
${SOURCES}
${HEADERS})