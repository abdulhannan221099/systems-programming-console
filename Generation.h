#ifndef GENERATION_H
#define GENERATION_H

#include <cstddef>
#include <string>

std::size_t parseDatasetSize(const std::string& value);
std::string pathInDirectory(const std::string& directory, const std::string& file);
void generateStudents(const std::string& directory, std::size_t count);

#endif
