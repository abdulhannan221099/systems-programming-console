#include "Generation.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>

std::string pathInDirectory(const std::string& directory, const std::string& file) {
    if (directory.empty() || directory.back() == '/' || directory.back() == '\\') {
        return directory + file;
    }
    return directory + '/' + file;
}

std::size_t parseDatasetSize(const std::string& value) {
    std::istringstream in(value);
    std::size_t count;
    if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos
        || !(in >> count) || count == 0 || count > 10000000) {
        throw std::runtime_error("Dataset size must be an integer from 1 to 10000000.");
    }
    return count;
}

void generateStudents(const std::string& directory, std::size_t count) {
    const std::string path = pathInDirectory(directory, "Students_" + std::to_string(count) + ".txt");
    const std::chrono::steady_clock::time_point started = std::chrono::steady_clock::now();
    std::ofstream out(path.c_str());
    if (!out) {
        throw std::runtime_error("Could not open generated file: " + path);
    }
    out << "FirstName LastName HW1 HW2 HW3 HW4 HW5 Exam\n";
    std::mt19937 engine(1701);
    std::uniform_int_distribution<int> mark(1, 10);
    for (std::size_t i = 0; i < count; ++i) {
        // Names are uniquely keyed by row; descending surnames exercise sorting.
        out << "Student" << i + 1 << " Group" << count - i;
        for (int j = 0; j < 6; ++j) {
            out << ' ' << mark(engine);
        }
        out << '\n';
    }
    out.close();
    if (!out) {
        throw std::runtime_error("Could not finish generated file: " + path);
    }
    std::cout << "Generated " << count << " records: " << path << " in "
              << std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count()
              << " s\n";
}
