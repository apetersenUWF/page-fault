#include "matrix.hpp"
#include "experiments.hpp"
#include <iostream> //for printing the final sum
#include <iomanip> //for printing the table

using namespace std;
Experiment::Experiment() {
  timer = StopWatch();
  sumAccumulator = 0;
}


vector<unsigned long long> Experiment::runReadRow() {
  if (ITERATIONS == 0) {
    return {};
  }
  vector<unsigned long long> times;
  times.reserve(ITERATIONS);
  for (unsigned int i = 0; i < ITERATIONS; i++) {
    timer.start();
    sumAccumulator += readRow();
    timer.stop();
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}


vector<unsigned long long> Experiment::runReadCol() {
  if (ITERATIONS == 0) {
    return {};
  }
  vector<unsigned long long> times;
  times.reserve(ITERATIONS);
  for (unsigned int i = 0; i < ITERATIONS; i++) {
    timer.start();
    sumAccumulator += readCol();
    timer.stop();
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}


vector<unsigned long long> Experiment::runWriteRow() {
  if (ITERATIONS == 0) {
    return {};
  }
  vector<unsigned long long> times;
  times.reserve(ITERATIONS);
  for (unsigned int i = 0; i < ITERATIONS; i++) {
    timer.start();
    writeRow();
    timer.stop();
    sumAccumulator += readRow(); //useless read to make sure that the compiler doesnt optimize away the writes
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}


vector<unsigned long long> Experiment::runWriteCol() {
  if (ITERATIONS == 0) {
    return {};
  }
  vector<unsigned long long> times;
  times.reserve(ITERATIONS);
  for (unsigned int i = 0; i < ITERATIONS; i++) {
    timer.start();
    writeCol();
    timer.stop();
    sumAccumulator += readCol(); //useless read to make sure that the compiler doesnt optimize away the writes
    times.push_back(timer.getElapsedTimeNs());
  }
  return times;
}

ExperimentData Experiment::runAllTests() {
  ExperimentData data;
  data.readRowTimes = runReadRow();
  data.readColTimes = runReadCol();
  data.writeRowTimes = runWriteRow();
  data.writeColTimes = runWriteCol();
  cout << sumAccumulator << endl;
  return data;
}

void Experiment::run() {
  ExperimentData data;
  data = runAllTests();
  unsigned int width = 20;
  unsigned long long readRowAvg = 0;
  unsigned long long readColAvg = 0;
  unsigned long long writeRowAvg = 0;
  unsigned long long writeColAvg = 0;
  cout  << setw(width) << " "
        << left << setw(width) << "Read Row"
        << left << setw(width) << "Read Col"
        << left << setw(width) << "Write Row"
        << left << setw(width) << "Write Col"
        << endl;
  for (unsigned int i = 0; i < ITERATIONS; i++) {
    readRowAvg += data.readRowTimes[i];
    readColAvg += data.readColTimes[i];
    writeRowAvg += data.writeRowTimes[i];
    writeColAvg += data.writeColTimes[i];

    if (i == ITERATIONS-1) {
      cout  << left << setw(width) << "AVERAGE"
            << left << setw(width) << readRowAvg/ITERATIONS
            << left << setw(width) << readColAvg/ITERATIONS
            << left << setw(width) << writeRowAvg/ITERATIONS
            << left << setw(width) << writeColAvg/ITERATIONS
            << endl;
    }
    else {
      cout  << left << setw(width) << i + 1 
            << left << setw(width) << data.readRowTimes[i]
            << left << setw(width) << data.readColTimes[i]
            << left << setw(width) << data.writeRowTimes[i]
            << left << setw(width) << data.writeColTimes[i]
            << endl;
    }
  }
  
} 