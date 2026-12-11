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
void retainPassing(Container& students, Container& below) {
    typename Container::iterator nextPassing = students.begin();
    for (typename Container::iterator student = students.begin(); student != students.end(); ++student) {
        if (isBelowPassingGrade(*student)) {
            below.push_back(*student);
        } else {
            if (nextPassing != student) {
                *nextPassing = *student;
            }
            ++nextPassing;
        }
    }
    students.erase(nextPassing, students.end());
}

void retainPassing(std::list<Person>& students, std::list<Person>& below) {
    std::list<Person>::iterator student = students.begin();
    while (student != students.end()) {
        std::list<Person>::iterator current = student++;
        if (isBelowPassingGrade(*current)) {
            below.splice(below.end(), students, current);
        }
    }
}

bool isPassingGrade(const Person& student) {
    return !isBelowPassingGrade(student);
}

template <class Container>
void retainPassingWithAlgorithm(Container&, Container&) {
    throw std::runtime_error("The algorithm variant is available only for list.");
}

void retainPassingWithAlgorithm(std::list<Person>& students, std::list<Person>& below) {
    std::list<Person>::iterator first = students.begin();
    while (first != students.end()) {
        first = std::find_if(first, students.end(), isBelowPassingGrade);
        if (first == students.end()) {
            break;
        }
        const std::list<Person>::iterator last = std::find_if(first, students.end(), isPassingGrade);
        below.splice(below.end(), students, first, last);
        first = last;
    }
}

template <class Container>
void measure(const std::string& container, const std::string& inputPath,
             const std::string& outputDirectory, const std::string& strategy) {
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

    const std::size_t rowCount = students.size();
    Container below, copiedPassing;
    if (strategy == "copy") {
        for (typename Container::const_iterator student = students.begin();
             student != students.end(); ++student) {
            if (isBelowPassingGrade(*student)) {
                below.push_back(*student);
            } else {
                copiedPassing.push_back(*student);
            }
        }
    } else if (strategy == "algorithm") {
        retainPassingWithAlgorithm(students, below);
    } else {
        retainPassing(students, below);
    }
    const Clock::time_point splitEnd = Clock::now();
    const Container& passing = strategy == "copy" ? copiedPassing : students;
    writeResults(pathInDirectory(outputDirectory, "below5.txt"), below);
    writeResults(pathInDirectory(outputDirectory, "atleast5.txt"), passing);
    const Clock::time_point writeEnd = Clock::now();

    std::cout << std::fixed << std::setprecision(6)
              << "container=" << container << ",strategy=" << strategy << ",rows=" << rowCount
              << ",below=" << below.size() << ",atleast=" << passing.size()
              << ",read_s=" << seconds(start, readEnd)
              << ",sort_s=" << seconds(readEnd, sortEnd)
              << ",split_s=" << seconds(sortEnd, splitEnd)
              << ",write_s=" << seconds(splitEnd, writeEnd)
              << ",total_s=" << seconds(start, writeEnd) << '\n';
}
}

void runBenchmark(const std::string& container, const std::string& inputPath,
                  const std::string& outputDirectory, const std::string& strategy) {
    if (strategy != "copy" && strategy != "retain" && strategy != "algorithm") {
        throw std::runtime_error("Choose benchmark strategy copy, retain or algorithm.");
    }
    if (strategy == "algorithm" && container != "list") {
        throw std::runtime_error("The algorithm variant is available only for list.");
    }
    if (container == "vector") {
        measure<std::vector<Person> >(container, inputPath, outputDirectory, strategy);
    } else if (container == "list") {
        measure<std::list<Person> >(container, inputPath, outputDirectory, strategy);
    } else if (container == "deque") {
        measure<std::deque<Person> >(container, inputPath, outputDirectory, strategy);
    } else {
        throw std::runtime_error("Choose benchmark container vector, list or deque.");
    }
}
