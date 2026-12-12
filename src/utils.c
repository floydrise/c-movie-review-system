#include "../include/utils.h"

#include <stdio.h>

void clearInpBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
