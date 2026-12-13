#include "../include/utils.h"

#include <stdio.h>

void clearBufferIntegers(int result) {
    //scanf returns 0 if doesnt find a match
    if (result != 1) {
        printf("Invalid input. Please enter a number.\n");
    }

    // Clear the invalid characters from the input buffer until newline
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}