#include "GradeFile.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
bool isHeader(const std::vector<std::string>& fields) {
    return fields.size() >= 3 &&
           ((fields.front() == "FirstName" && fields[1] == "LastName" &&
             fields.back() == "Exam") ||
            (fields.front() == "Name" && fields[1] == "Surname" &&
             fields.back() == "Exam") ||
            (fields.front() == "Vardas" && fields[1] == "Pavarde" &&
             fields.back() == "Egz."));
}

int parseMark(const std::string& field, std::size_t lineNumber) {
    std::istringstream parser(field);
    int mark;
    char extra;
    if (!(parser >> mark) || (parser >> extra) || mark < 1 || mark > 10) {
        throw std::runtime_error("Invalid mark on line " + std::to_string(lineNumber) +
                                 ": " + field);
    }
    return mark;
}
}

std::vector<Person> readStudents(std::istream& in) {
    std::vector<Person> students;
    std::string line, field;
    std::size_t lineNumber = 0;
    std::size_t headerWidth = 0;
    bool firstRecord = true;
    while (std::getline(in, line)) {
        ++lineNumber;
        std::istringstream row(line);
        std::vector<std::string> fields;
        while (row >> field) {
            fields.push_back(field);
        }
        if (fields.empty()) {
            continue;
        }
        if (firstRecord && isHeader(fields)) {
            headerWidth = fields.size();
            firstRecord = false;
            continue;
        }
        firstRecord = false;
        if (fields.size() < 3 || (headerWidth && fields.size() != headerWidth)) {
            throw std::runtime_error("Wrong number of fields on line " +
                                     std::to_string(lineNumber) + ".");
        }
        std::vector<int> homework;
        for (std::size_t i = 2; i + 1 < fields.size(); ++i) {
            homework.push_back(parseMark(fields[i], lineNumber));
        }
        const int exam = parseMark(fields.back(), lineNumber);
        students.push_back(Person(fields[0], fields[1], homework, exam));
    }
    if (!in.eof()) {
        throw std::runtime_error("The student file could not be read completely.");
    }
    if (students.empty()) {
        throw std::runtime_error("The student file contains no student records.");
    }
    return students;
}

bool compareByName(const Person& left, const Person& right) {
    if (left.surname() == right.surname()) {
        return left.name() < right.name();
    }
    return left.surname() < right.surname();
}

void writeGradeTable(std::ostream& out, const std::vector<Person>& students) {
    std::size_t nameWidth = 12, surnameWidth = 12;
    for (std::size_t i = 0; i < students.size(); ++i) {
        nameWidth = std::max(nameWidth, students[i].name().size() + 2);
        surnameWidth = std::max(surnameWidth, students[i].surname().size() + 2);
    }
    const std::ios::fmtflags flags = out.flags();
    const std::streamsize precision = out.precision();
    out << std::left << std::setw(nameWidth) << "First name"
        << std::setw(surnameWidth) << "Surname" << std::right
        << std::setw(14) << "Final (Avg.)" << std::setw(14) << "Final (Med.)" << '\n'
        << std::string(nameWidth + surnameWidth + 28, '-') << '\n'
        << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < students.size(); ++i) {
        const Person& student = students[i];
        out << std::left << std::setw(nameWidth) << student.name()
            << std::setw(surnameWidth) << student.surname() << std::right
            << std::setw(14) << student.finalAverage()
            << std::setw(14) << student.finalMedian() << '\n';
    }
    out.flags(flags);
    out.precision(precision);
}
