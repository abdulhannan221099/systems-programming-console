#ifndef GRADE_FILE_H
#define GRADE_FILE_H

#include "Person.h"

#include <iosfwd>
#include <vector>

// The optional header declares the expected number of marks in each row.
std::vector<Person> readStudents(std::istream& in);
bool compareByName(const Person& left, const Person& right);
void writeGradeTable(std::ostream& out, const std::vector<Person>& students);

#endif
