#ifndef RATING_PLATFORM_PROJECT_RATING_H
#define RATING_PLATFORM_PROJECT_RATING_H

#define COMMENT_LEN 100
#include "user.h"
#include "title.h"

typedef struct {
    int userId;
    int titleId;
    int score;
    char comment[COMMENT_LEN];
} rating_t;

void createRating(rating_t *rating, int userId, int titleId, int score, const char *comment);

void printRating(rating_t *rating);

void rateTitleMenu(int userId, titlesData_t *titlesData);

void askForTitle(int *titleId, titlesData_t *titlesData);

void askForScore(int *score);

void askForComment(char comment[COMMENT_LEN]);

bool insertRating(int userId, int titleId, int score, char comment[COMMENT_LEN]);

#endif //RATING_PLATFORM_PROJECT_RATING_H
