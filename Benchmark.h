#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>

void runBenchmark(const std::string& container, const std::string& inputPath,
                  const std::string& outputDirectory, const std::string& strategy = "copy");

#endif
