/**
* matrix.cpp
*
* Ayden Petersen
* Jackson Puls
* Project 4 - page-fault
*
*/
#include "matrix.hpp"

char matrix[PAGES][PAGE_SIZE]; //The matrix that will be operated on 4096x20480

void writeRow() { //Thos function writes a value to every element of the matrix row-wise
    for (unsigned int i = 0; i < PAGES; i++) {
        for (unsigned int j = 0; j < PAGE_SIZE; j++) {
            matrix[i][j] = '$';
        }
    }
}

void writeCol() { //Thos function writes a value to every element of the matrix column-wise
    for (unsigned int i = 0; i < PAGE_SIZE; i++) {
        for (unsigned int j = 0; j < PAGES; j++) {
            matrix[j][i] = '$';
        }
    }
}


//Read functions have a useless summing operation
//If the data is read but unused then the compiler will not run the for loops
//The sum will later be printed in the experiment to make sure the read data effects the final output

unsigned long long readRow() { //Thos function reads the value from every element of the matrix row-wise
    unsigned long long sum = 0; //Declare a variable to store the sum
    for (unsigned int i = 0; i < PAGES; i++) {
        for (unsigned int j = 0; j < PAGE_SIZE; j++) {
            char read = matrix[i][j];
            sum += read; //sum every element to return at the end
        }
    }
    return sum; //return the sum
}

unsigned long long readCol() { //Thos function reads the value from every element of the matrix column-wise
    unsigned long long sum = 0; //declare a variable to store the sum
    for (unsigned int i = 0; i < PAGE_SIZE; i++) {
        for (unsigned int j = 0; j < PAGES; j++) {
            char read = matrix[j][i];
            sum += read; //sum all the values
        }
    }
    return sum;
}