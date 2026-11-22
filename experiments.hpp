#pragma once
#include <vector>
#include "stopwatch.hpp"
const unsigned int ITERATIONS = 10;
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

    std::vector<unsigned long long> runReadRow();
    std::vector<unsigned long long> runReadCol();
    std::vector<unsigned long long> runWriteRow();
    std::vector<unsigned long long> runWriteCol();
    ExperimentData runAllTests();
  public:
    Experiment();
    void run();
};