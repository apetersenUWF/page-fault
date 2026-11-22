/**
* experiments.cpp
*
* Ayden Petersen
* Jackson Puls
* Project 4 - page-fault
*
*/
#include "matrix.hpp"
#include "experiments.hpp"
#include <iostream> //for printing the final sum
#include <iomanip> //for printing the table

using namespace std;

//Default Constructor
Experiment::Experiment() {
  timer = StopWatch();
  sumAccumulator = 0;
}

//Run the read row-wise experiment
vector<unsigned long long> Experiment::runReadRow() {
  if (ITERATIONS == 0) { //if ITERATIONS is 0 do nothing
    return {};
  }
  vector<unsigned long long> times; //declare a vector to store the runtimes
  times.reserve(ITERATIONS); //reserve ITERATIONS length vector
  for (unsigned int i = 0; i < ITERATIONS; i++) { //repeat ITERATIONS times
    timer.start(); //start timing
    sumAccumulator += readRow(); //run the operation, store the result
    timer.stop(); //stop timing
    times.push_back(timer.getElapsedTimeNs()); //record the time
  }
  return times;
}

//Run the read column-wise experiment
vector<unsigned long long> Experiment::runReadCol() {
  if (ITERATIONS == 0) { //if ITERATIONS = 0 do nothing
    return {};
  }
  vector<unsigned long long> times; //declare a vector to store the runtimes
  times.reserve(ITERATIONS); //reserve ITERATIONS length vector
  for (unsigned int i = 0; i < ITERATIONS; i++) { //repeat ITERATIONS times
    timer.start(); //start timing
    sumAccumulator += readCol(); //run the operation, store the result
    timer.stop(); //stop timing
    times.push_back(timer.getElapsedTimeNs()); //record the time
  }
  return times;
}

//Run the write row-wise experiment
vector<unsigned long long> Experiment::runWriteRow() {
  if (ITERATIONS == 0) { //If iterations is 0 do nothing
    return {};
  }
  vector<unsigned long long> times; //Declare a vector to store the runtimes
  times.reserve(ITERATIONS); //Reserve iterations memory for the vector
  for (unsigned int i = 0; i < ITERATIONS; i++) { //Repeat everything ITERATIONS times
    timer.start(); //start timing
    writeRow(); //do the operation
    timer.stop(); //stop timing
    sumAccumulator += readRow();  //useless read to make sure that the compiler doesnt optimize away the writes
                                  //done outside the timer so only the time for the write is recorded
    times.push_back(timer.getElapsedTimeNs()); //record the time
  }
  return times;
}

//Run the write column-wise experiment
vector<unsigned long long> Experiment::runWriteCol() {
  if (ITERATIONS == 0) { //If iterations is 0 do nothing
    return {};
  }
  vector<unsigned long long> times; //declare a vector to hold the times
  times.reserve(ITERATIONS); //reserve ITERATIONS memory for the vector
  for (unsigned int i = 0; i < ITERATIONS; i++) { //Repeat everything ITERATIONS times
    timer.start(); //start timing
    writeCol(); //do the operation
    timer.stop(); //stop timing
    sumAccumulator += readCol();  //useless read to make sure that the compiler doesnt optimize away the writes
                                  //done outside the timer so only the time for the write is recorded
    times.push_back(timer.getElapsedTimeNs()); //record the time
  }
  return times;
}

ExperimentData Experiment::runAllTests() { //run all the tests and package the data nicely
  ExperimentData data;
  data.readRowTimes = runReadRow();
  data.readColTimes = runReadCol();
  data.writeRowTimes = runWriteRow();
  data.writeColTimes = runWriteCol();
  cerr << sumAccumulator << endl; //output the sum of all the reads so that the compiler is forced to run all the loops
                                  //output to stderr so it doesnt pollute the csv file output
  return data;
}

void Experiment::run() { //Run the experiments and print a table of results
  ExperimentData data;
  data = runAllTests(); //record the data from all the tests
  unsigned int width = 12; //this is the width of each column in the table
  //declare averages for each of the experiments' runtimes
  unsigned long long readRowAvg = 0;
  unsigned long long readColAvg = 0;
  unsigned long long writeRowAvg = 0;
  unsigned long long writeColAvg = 0;
  //print the headers
  cout  << setw(width) << " "
        << left << setw(width) << "Read Row"
        << left << setw(width) << "Read Col"
        << left << setw(width) << "Write Row"
        << left << setw(width) << "Write Col"
        << endl;
  for (unsigned int i = 0; i < ITERATIONS; i++) { //Run everything ITERATIONS times
    //each time, sum the results into the cooresponding average variable
    readRowAvg += data.readRowTimes[i];
    readColAvg += data.readColTimes[i];
    writeRowAvg += data.writeRowTimes[i];
    writeColAvg += data.writeColTimes[i];

    if (i == ITERATIONS-1) { //if this is the final row of the table
      //print AVERAGE as the row title, then compute and print the averages
      cout  << left << setw(width) << "AVERAGE"
            << left << setw(width) << readRowAvg/ITERATIONS
            << left << setw(width) << readColAvg/ITERATIONS
            << left << setw(width) << writeRowAvg/ITERATIONS
            << left << setw(width) << writeColAvg/ITERATIONS
            << endl;
    }
    else { //if this isnt the last row of the table
      //print the experiment number (1-ITERATIONS)
      //Then print the result from each experiment
      cout  << left << setw(width) << i + 1 
            << left << setw(width) << data.readRowTimes[i]
            << left << setw(width) << data.readColTimes[i]
            << left << setw(width) << data.writeRowTimes[i]
            << left << setw(width) << data.writeColTimes[i]
            << endl;
    }
  }
  
} 