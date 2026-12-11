#include "Person.h"

#include <iomanip>
#include <istream>
#include <numeric>
#include <ostream>
#include <sstream>

namespace {
bool readMark(std::istream& in, int& mark) {
    std::string token;
    if (!(in >> token)) {
        return false;
    }
    std::istringstream parser(token);
    char extra;
    if (!(parser >> mark) || (parser >> extra) || mark < 1 || mark > 10) {
        in.setstate(std::ios::failbit);
        return false;
    }
    return true;
}
}

Person::Person() : exam_(0) {}

Person::Person(const std::string& name, const std::string& surname,
               const std::vector<int>& homework, int exam)
    : name_(name), surname_(surname), homework_(homework), exam_(exam) {}

Person::Person(const Person& other)
    : name_(other.name_), surname_(other.surname_), homework_(other.homework_),
      exam_(other.exam_) {}

Person& Person::operator=(const Person& other) {
    if (this != &other) {
        name_ = other.name_;
        surname_ = other.surname_;
        homework_ = other.homework_;
        exam_ = other.exam_;
    }
    return *this;
}

Person::~Person() {
    // Strings and the vector release their own storage.
}

const std::string& Person::name() const { return name_; }
const std::string& Person::surname() const { return surname_; }
const std::vector<int>& Person::homework() const { return homework_; }
int Person::exam() const { return exam_; }

double Person::finalAverage() const {
    double average = 0.0;
    if (!homework_.empty()) {
        average = std::accumulate(homework_.begin(), homework_.end(), 0.0)
                  / homework_.size();
    }
    return 0.4 * average + 0.6 * exam_;
}

std::istream& operator>>(std::istream& in, Person& person) {
    std::string name, surname;
    std::vector<int> marks(3);
    int exam;
    if ((in >> name >> surname) && readMark(in, marks[0])
        && readMark(in, marks[1]) && readMark(in, marks[2])
        && readMark(in, exam)) {
        person = Person(name, surname, marks, exam);
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Person& person) {
    const std::ios::fmtflags flags = out.flags();
    const std::streamsize precision = out.precision();
    out << person.name_ << ' ' << person.surname_ << ": "
        << std::fixed << std::setprecision(2) << person.finalAverage();
    out.flags(flags);
    out.precision(precision);
    return out;
}
