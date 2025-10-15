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

#define ROWS 3000
#define COLS 500
int arr2D[ROWS][COLS];

int main() {
    for (int col = 0; col < COLS; col++) {
        for (int row = 0; row < ROWS; row++) {
            arr2D[row][col] = row + col;
        }
    }
    return 0;
}
