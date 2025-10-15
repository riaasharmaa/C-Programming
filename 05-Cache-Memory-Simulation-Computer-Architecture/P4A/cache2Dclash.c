////////////////////////////////////////////////////////////////////////////////
// Semester:         CS 354 Lecture 001      SPRING 2024
// Grade Group:      gg9
// Instructor:       deppeler
// 
// Author:           Ria Sharma
// Email:            rsharma78@wisc.edu
// CS Login:         ria
//////////////////////////// 80 columns wide ///////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>

#define ITERATIONS 100
#define ROWS 128
#define COLS 8
int arr2D[ROWS][COLS];

int main() {
    for (int iter = 0; iter < ITERATIONS; iter++) {
        for (int row = 0; row < ROWS; row += 64) { // Notice the row increment of 64
            for (int col = 0; col < COLS; col++) {
                arr2D[row][col] = iter + row + col;
            }
        }
    }
    return 0;
}
