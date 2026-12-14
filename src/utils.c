#include "../include/utils.h"

#include <stdio.h>

bool clearBufferIntegers(int result) {
    // Clear the invalid characters from the input buffer until newline
    clearBuffer();
    //scanf returns 0 if doesnt find a match
    if (result != 1) {
        printf("Invalid input. Please enter a number.\n");
        return false;
    }
    return true;
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Comparator function for integer values
int compareInts(const void *a, const void *b) {
    return *(int *) a - *(int *) b;
}
