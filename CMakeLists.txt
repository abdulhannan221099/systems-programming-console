cmake_minimum_required(VERSION 3.10)
project(StudentGradeCalculator LANGUAGES CXX)

add_executable(grade_app main.cpp Person.cpp GradeFile.cpp Generation.cpp Benchmark.cpp)
set_target_properties(grade_app PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO)
