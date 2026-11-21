#include "matrix.hpp"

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

int readRow() {
    int sum = 0;
    for (unsigned int i = 0; i < PAGES; i++) {
        for (unsigned int j = 0; j < PAGE_SIZE; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

int readCol() {
    int sum = 0;
    for (unsigned int i = 0; i < PAGE_SIZE; i++) {
        for (unsigned int j = 0; j < PAGES; j++) {
            sum += matrix[j][i];
        }
    }
    return sum;
}