#include "Benchmark.h"
#include "Generation.h"
#include "GradeFile.h"

#include <algorithm>
#include <chrono>
#include <deque>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <stdexcept>

namespace {
typedef std::chrono::steady_clock Clock;

double seconds(Clock::time_point start, Clock::time_point end) {
    return std::chrono::duration<double>(end - start).count();
}

template <class Container>
void writeResults(const std::string& path, const Container& students) {
    std::ofstream out(path.c_str());
    if (!out) {
        throw std::runtime_error("Could not open grade output: " + path);
    }
    out << "FirstName LastName FinalAverage FinalMedian\n"
        << std::fixed << std::setprecision(2);
    for (typename Container::const_iterator student = students.begin();
         student != students.end(); ++student) {
        out << student->name() << ' ' << student->surname() << ' '
            << student->finalAverage() << ' ' << student->finalMedian() << '\n';
    }
    out.close();
    if (!out) {
        throw std::runtime_error("Could not finish grade output: " + path);
    }
}
void sortStudents(std::vector<Person>& students) {
    std::sort(students.begin(), students.end(), compareByName);
}

void sortStudents(std::list<Person>& students) {
    students.sort(compareByName);
}

void sortStudents(std::deque<Person>& students) {
    std::sort(students.begin(), students.end(), compareByName);
}

bool isBelowPassingGrade(const Person& student) {
    // Compare using whole numbers so a grade exactly equal to 5 passes.
    const std::vector<int>& homework = student.homework();
    const long long count = homework.empty() ? 1 : homework.size();
    long long total = 0;
    for (std::size_t i = 0; i < homework.size(); ++i) {
        total += homework[i];
    }
    return 2 * total + 3 * student.exam() * count < 25 * count;
}

template <class Container>
void measure(const std::string& container, const std::string& inputPath,
             const std::string& outputDirectory) {
    const Clock::time_point start = Clock::now();
    std::ifstream input(inputPath.c_str());
    if (!input) {
        throw std::runtime_error("Could not open benchmark input: " + inputPath);
    }
    Container students;
    StudentFileReader reader(input);
    Person record;
    while (reader.next(record)) {
        students.push_back(record);
    }
    if (students.empty()) {
        throw std::runtime_error("The student file contains no student records.");
    }
    input.close();
    const Clock::time_point readEnd = Clock::now();
    sortStudents(students);
    const Clock::time_point sortEnd = Clock::now();

    Container below, atLeast;
    for (typename Container::const_iterator student = students.begin();
         student != students.end(); ++student) {
        if (isBelowPassingGrade(*student)) {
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
}

void runBenchmark(const std::string& container, const std::string& inputPath,
                  const std::string& outputDirectory) {
    if (container == "vector") {
        measure<std::vector<Person> >(container, inputPath, outputDirectory);
    } else if (container == "list") {
        measure<std::list<Person> >(container, inputPath, outputDirectory);
    } else if (container == "deque") {
        measure<std::deque<Person> >(container, inputPath, outputDirectory);
    } else {
        throw std::runtime_error("Choose benchmark container vector, list or deque.");
    }
}
