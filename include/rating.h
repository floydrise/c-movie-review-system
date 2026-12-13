#ifndef RATING_PLATFORM_PROJECT_RATING_H
#define RATING_PLATFORM_PROJECT_RATING_H

#define COMMENT_LEN 100
#include "../include/user.h"

typedef struct {
    int userId;
    int titleId;
    int score;
    char comment[COMMENT_LEN];
} rating_t;

void createRating(rating_t *rating, int userId, int titleId, int score, const char *comment);

void printRating(rating_t *rating);



#endif //RATING_PLATFORM_PROJECT_RATING_H
