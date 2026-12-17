#ifndef RATINGPLATFORMPROJECT_UTILS_H
#define RATINGPLATFORMPROJECT_UTILS_H

// Clears the input buffer and reports whether integer input was valid.
bool clearBufferIntegers(int result);

// Discards remaining characters from the input buffer.
void clearBuffer();

// Compares two integers for sorting or searching.
int compareInts(const void *a, const void *b);

#endif //RATINGPLATFORMPROJECT_UTILS_H
