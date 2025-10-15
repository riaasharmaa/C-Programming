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

#define ARRAY_SIZE 100000
int arr[ARRAY_SIZE];

int main() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i;
    }
    return 0;
}
