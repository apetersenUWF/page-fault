#include "matrix.hpp"

char matrix[PAGES][PAGE_SIZE];

void writeRow() {
    for (unsigned int i = 0; i < PAGES; i++) {
        for (unsigned int j = 0; j < PAGE_SIZE; j++) {
            matrix[i][j] = '$';
        }
    }
}

void writeCol() {
    for (unsigned int i = 0; i < PAGE_SIZE; i++) {
        for (unsigned int j = 0; j < PAGES; j++) {
            matrix[j][i] = '$';
        }
    }
}

unsigned long long readRow() {
    unsigned long long sum = 0;
    for (unsigned int i = 0; i < PAGES; i++) {
        for (unsigned int j = 0; j < PAGE_SIZE; j++) {
            char read = matrix[i][j];
            sum += read;
        }
    }
    return sum;
}

unsigned long long readCol() {
    unsigned long long sum = 0;
    for (unsigned int i = 0; i < PAGE_SIZE; i++) {
        for (unsigned int j = 0; j < PAGES; j++) {
            char read = matrix[j][i];
            sum += read;
        }
    }
    return sum;
}