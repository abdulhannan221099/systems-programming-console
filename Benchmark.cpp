#include "Benchmark.h"
#include "Generation.h"
#include "GradeFile.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
typedef std::chrono::steady_clock Clock;

double seconds(Clock::time_point start, Clock::time_point end) {
    return std::chrono::duration<double>(end - start).count();
}

void writeResults(const std::string& path, const std::vector<Person>& students) {
    std::ofstream out(path.c_str());
    if (!out) {
        throw std::runtime_error("Could not open grade output: " + path);
    }
    out << "FirstName LastName FinalAverage FinalMedian\n"
        << std::fixed << std::setprecision(2);
    for (std::vector<Person>::const_iterator student = students.begin();
         student != students.end(); ++student) {
        out << student->name() << ' ' << student->surname() << ' '
            << student->finalAverage() << ' ' << student->finalMedian() << '\n';
    }
    out.close();
    if (!out) {
        throw std::runtime_error("Could not finish grade output: " + path);
    }
}
}

void runBenchmark(const std::string& container, const std::string& inputPath,
                  const std::string& outputDirectory) {
    if (container != "vector") {
        throw std::runtime_error("This version supports the vector benchmark.");
    }
    const Clock::time_point start = Clock::now();
    std::ifstream input(inputPath.c_str());
    if (!input) {
        throw std::runtime_error("Could not open benchmark input: " + inputPath);
    }
    std::vector<Person> students = readStudents(input);
    input.close();
    const Clock::time_point readEnd = Clock::now();
    std::sort(students.begin(), students.end(), compareByName);
    const Clock::time_point sortEnd = Clock::now();

    std::vector<Person> below, atLeast;
    for (std::vector<Person>::const_iterator student = students.begin();
         student != students.end(); ++student) {
        if (student->finalAverage() < 5.0) {
            below.push_back(*student);
        } else {
            atLeast.push_back(*student);
        }
    }
    const Clock::time_point splitEnd = Clock::now();
    writeResults(pathInDirectory(outputDirectory, "below5.txt"), below);
    writeResults(pathInDirectory(outputDirectory, "atleast5.txt"), atLeast);
    const Clock::time_point writeEnd = Clock::now();

    std::cout << std::fixed << std::setprecision(6)
              << "container=" << container << ",rows=" << students.size()
              << ",below=" << below.size() << ",atleast=" << atLeast.size()
              << ",read_s=" << seconds(start, readEnd)
              << ",sort_s=" << seconds(readEnd, sortEnd)
              << ",split_s=" << seconds(sortEnd, splitEnd)
              << ",write_s=" << seconds(splitEnd, writeEnd)
              << ",total_s=" << seconds(start, writeEnd) << '\n';
}
