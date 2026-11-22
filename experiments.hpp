/**
* experiments.hpp
*
* Ayden Petersen
* Jackson Puls
* Project 4 - page-fault
*
*/
#pragma once
#include <vector>
#include "stopwatch.hpp"

const unsigned int ITERATIONS = 10;

/*
 * A structure to hold the results from all of the experiments
*/
struct ExperimentData {
  //Each vector holds the runtimes for each of the experiments
  std::vector<unsigned long long> readRowTimes;
  std::vector<unsigned long long> readColTimes;
  std::vector<unsigned long long> writeRowTimes;
  std::vector<unsigned long long> writeColTimes;
};

/*
 * The Experiments class holds the methods to run all of the different memory operation
 * experiments on the matrix. Each experiment will be run ITERATIONS number of times and the
 * runtime of each will be recorded in nanoseconds. At the end a table will be printed that displays
 * the results of each run with the average printed at the end.
*/
class Experiment {
  private:
    StopWatch timer; //A timer used to get the runtime of the experiments
    unsigned long long sumAccumulator;  // Accumulates the sums from all the useless read operations
                                        // Printed at the end so the compiler will be forced to run all of the code

    //Each of these functions runs its respective experiment on the read row, read col, etc. memory operations
    //The experiment is repeated ITERATIONS number of times and the runtime of each is recorded
    //A vector of the runtimes is returned at the end of each experiment                                    
    std::vector<unsigned long long> runReadRow();
    std::vector<unsigned long long> runReadCol();
    std::vector<unsigned long long> runWriteRow();
    std::vector<unsigned long long> runWriteCol();
    //This function runs all of the experiments above and packages the data into an ExperimentData structure and returns it
    ExperimentData runAllTests();
  public:
    Experiment(); //Defualt constructor, creates the timer and initializes the sumAccumulator
    void run(); //This is the main function, runs all the experiments and prints the data in a table
};