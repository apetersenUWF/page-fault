/**
* main.cpp
*
* Ayden Petersen
* Jackson Puls
* Project 4 - page-fault
*
*/
#include <sys/prctl.h>

#include "experiments.hpp"

int main(int argc, char** argv) {
    prctl(PR_SET_THP_DISABLE, 1, 0, 0, 0); // Disables hugepages, in case if they are enabled on the host machine for some reason.

    Experiment experiments;
    experiments.run(); //run the tests and print the table
    return 0;
}