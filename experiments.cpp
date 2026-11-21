#include "matrix.hpp"
#include "experiments.hpp"
#include <iostream> //for printing the final sum

Experiment::Experiment() {
  timer = StopWatch();
  sumAccumulator = 0;
}


std::vector<unsigned long long> Experiment::runReadRow(unsigned int iterations) {
  if (iterations == 0) {
    return {};
  }
  std::vector<unsigned long long> times;
  times.reserve(iterations);
  for (unsigned int i = 0; i < iterations; i++) {
    timer.start();
    sumAccumulator += readRow();
    timer.stop();
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}


std::vector<unsigned long long> Experiment::runReadCol(unsigned int iterations) {
  if (iterations == 0) {
    return {};
  }
  std::vector<unsigned long long> times;
  times.reserve(iterations);
  for (unsigned int i = 0; i < iterations; i++) {
    timer.start();
    sumAccumulator += readCol();
    timer.stop();
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}


std::vector<unsigned long long> Experiment::runWriteRow(unsigned int iterations) {
  if (iterations == 0) {
    return {};
  }
  std::vector<unsigned long long> times;
  times.reserve(iterations);
  for (unsigned int i = 0; i < iterations; i++) {
    timer.start();
    writeRow();
    timer.stop();
    sumAccumulator += readRow(); //useless read to make sure that the compiler doesnt optimize away the writes
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}


std::vector<unsigned long long> Experiment::runWriteCol(unsigned int iterations) {
  if (iterations == 0) {
    return {};
  }
  std::vector<unsigned long long> times;
  times.reserve(iterations);
  for (unsigned int i = 0; i < iterations; i++) {
    timer.start();
    writeCol();
    timer.stop();
    sumAccumulator += readCol(); //useless read to make sure that the compiler doesnt optimize away the writes
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}

ExperimentData Experiment::run() {
  ExperimentData data;
  data.readRowTimes = runReadRow();
  data.readColTimes = runReadCol();
  data.writeRowTimes = runWriteRow();
  data.writeColTimes = runWriteCol();
  std::cout << sumAccumulator << std::endl;
  return data;
}