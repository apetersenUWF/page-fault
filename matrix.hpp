/**
* matrix.hpp
*
* Ayden Petersen
* Jackson Puls
* Project 4 - page-fault
*
*/
#pragma once

const unsigned int PAGE_SIZE = 4096; //Number of columns in the matrix
const unsigned int PAGES = 20480; //Number of rows in the matrix
extern char matrix[PAGES][PAGE_SIZE]; //this is the matrix that will be operated on, declared extern so it can be used in multiple files

/*
 * This function writes a character to each element of 'matrix' going row by row
*/
void writeRow();
/*
 * This function writes a character to each element of 'matrix' going column by column
*/
void writeCol();
/*
 * This function reads a character from each element of 'matrix' going row by row.
 * Returns the sum of the elements so the compiler doesnt optimize away the code.
*/
unsigned long long readRow();
/*
 * This function reads a character from each element of 'matrix' going column by column.
 * Returns the sum of the elements so the compiler doesnt optimize away the code.
*/
unsigned long long readCol();