#pragma once
#include <vector>
#include "stopwatch.hpp"
const unsigned int DEFAULT_ITERATIONS = 10;
struct ExperimentData {
  std::vector<unsigned long long> readRowTimes;
  std::vector<unsigned long long> readColTimes;
  std::vector<unsigned long long> writeRowTimes;
  std::vector<unsigned long long> writeColTimes;
};
class Experiment {
  private:
    StopWatch timer;
    unsigned long long sumAccumulator;

    std::vector<unsigned long long> runReadRow(unsigned int iterations = DEFAULT_ITERATIONS);
    std::vector<unsigned long long> runReadCol(unsigned int iterations = DEFAULT_ITERATIONS);
    std::vector<unsigned long long> runWriteRow(unsigned int iterations = DEFAULT_ITERATIONS);
    std::vector<unsigned long long> runWriteCol(unsigned int iterations = DEFAULT_ITERATIONS);
  public:
    Experiment();
    ExperimentData run();
};