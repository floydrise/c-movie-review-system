#include "../include/rating.h"

#include <stdio.h>
#include <string.h>

void createRating(rating_t *rating, int userId, int titleId, const int score, const char *comment) {
    rating->userId = userId;
    rating->titleId = titleId;
    rating->score = score; // rating should be between 1 and 5, make sure you validate when taking user input
    strncpy(rating->comment, comment, COMMENT_LEN - 1);
    rating->comment[COMMENT_LEN - 1] = '\0';
}

void printRating(rating_t *rating) {
    printf("\n*** RATING ***\n");
    printf("User ID: %d\n", rating->userId);
    printf("Title ID: %d\n", rating->titleId);
    printf("Score: %d\n", rating->score);
    printf("Comment: %s\n", rating->comment);
}

