#pragma once

const unsigned int PAGE_SIZE = 4096;
const unsigned int PAGES = 20480;
extern char matrix[PAGES][PAGE_SIZE];

//This function writes a character to each element of 'matrix' going row by row
void writeRow();
//This function writes a character to each element of 'matrix' going column by column
void writeCol();
//This function reads a character from each element of 'matrix' going row by row and sums the ascii values so the compiler doesnt optimize away the code
unsigned long long readRow();
//This function reads a character from each element of 'matrix' going column by column and sums the ascii values so the compiler doesnt optimize away the code
unsigned long long readCol();