cmake_minimum_required(VERSION 3.20)
cmake_policy(SET CMP0167 NEW)

project(ChessCoach LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add subdirectories
add_subdirectory(libs/chessparser)
# You can add apps/ later when you have executables

