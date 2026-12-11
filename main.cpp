#include "Benchmark.h"
#include "Generation.h"
#include "GradeFile.h"
#include "Person.h"

#include <algorithm>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {
bool readGeneratedStudent(Person& student) {
    std::string name, surname, count;
    std::cout << "Enter first name, surname and a homework count (1-100):\n";
    if (!(std::cin >> name >> surname >> count) || count.empty() || count.size() > 3
        || count.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    const int size = std::stoi(count);
    if (size < 1 || size > 100) {
        return false;
    }

    std::random_device seed;
    std::mt19937 engine(seed());
    std::uniform_int_distribution<int> mark(1, 10);
    std::vector<int> homework;
    std::cout << "Generated homework:";
    for (int i = 0; i < size; ++i) {
        homework.push_back(mark(engine));
        std::cout << ' ' << homework.back();
    }
    const int exam = mark(engine);
    std::cout << "\nGenerated exam: " << exam << '\n';
    student = Person(name, surname, homework, exam);
    return true;
}
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 1 && std::string(argv[1]) == "generate") {
            if (argc == 4) {
                generateStudents(argv[2], parseDatasetSize(argv[3]));
            } else if (argc == 3) {
                const std::size_t sizes[] = {1000, 10000, 100000, 1000000, 10000000};
                for (std::size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
                    generateStudents(argv[2], sizes[i]);
                }
            } else {
                std::cerr << "Usage: grade_app generate OUTPUT_DIR [ROWS]\n";
                return 1;
            }
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "benchmark") {
            if (argc != 5 && argc != 6) {
                std::cerr << "Usage: grade_app benchmark vector|list|deque INPUT_FILE OUTPUT_DIR [copy|retain|algorithm]\n";
                return 1;
            }
            runBenchmark(argv[2], argv[3], argv[4], argc == 6 ? argv[5] : "copy");
            return 0;
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    std::cout << "1. Manual entry\n2. Random marks\n3. Read student file\n4. Benchmark containers\nChoose a mode:\n";
    std::string mode;
    if (!(std::cin >> mode) || (mode != "1" && mode != "2" && mode != "3" && mode != "4")) {
        std::cerr << "Choose mode 1, 2, 3 or 4.\n";
        return 1;
    }

    if (mode == "4") {
        std::string container, strategy, path, outputDirectory;
        std::cout << "Choose a container (vector, list, deque):\n";
        std::cin >> container;
        std::cout << "Choose a strategy (copy, retain, or algorithm for list):\n";
        std::cin >> strategy;
        std::cin.ignore(10000, '\n');
        std::cout << "Enter the input file path:\n";
        std::getline(std::cin, path);
        std::cout << "Enter the existing output directory path:\n";
        std::getline(std::cin, outputDirectory);
        if (!std::cin || path.empty() || outputDirectory.empty()) {
            std::cerr << "Enter both paths.\n";
            return 1;
        }
        try {
            runBenchmark(container, path, outputDirectory, strategy);
        } catch (const std::exception& error) {
            std::cerr << error.what() << '\n';
            return 1;
        }
        return 0;
    }

    if (mode == "3") {
        const std::string path = argc > 1 ? argv[1] : "Students.txt";
        std::ifstream input(path.c_str());
        if (!input) {
            std::cerr << "Could not open student file: " << path << '\n';
            return 1;
        }
        try {
            std::vector<Person> students = readStudents(input);
            std::sort(students.begin(), students.end(), compareByName);
            writeGradeTable(std::cout, students);
        } catch (const std::exception& error) {
            std::cerr << error.what() << '\n';
            return 1;
        }
        return 0;
    }

    std::cout << "A. Average\nM. Median\nChoose a calculation:\n";
    std::string method;
    if (!(std::cin >> method)
        || (method != "A" && method != "a" && method != "M" && method != "m")) {
        std::cerr << "Choose A or M.\n";
        return 1;
    }

    Person student;
    if (mode == "1") {
        std::cout << "Enter first name, surname, homework marks, 0, and the exam mark:\n";
        if (!(std::cin >> student)) {
            std::cerr << "Invalid or incomplete student record.\n";
            return 1;
        }
    } else if (!readGeneratedStudent(student)) {
        std::cerr << "Invalid student name or homework count.\n";
        return 1;
    }

    if (method == "A" || method == "a") {
        std::cout << student << " (Average)\n";
    } else {
        std::cout << student.name() << ' ' << student.surname() << ": "
                  << std::fixed << std::setprecision(2) << student.finalMedian() << " (Median)\n";
    }
}
