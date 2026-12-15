#ifndef RATING_PLATFORM_PROJECT_RATING_H
#define RATING_PLATFORM_PROJECT_RATING_H

#define COMMENT_LEN 100
#define RATINGS_MAX_SIZE 200

#include "title.h"

typedef struct {
    int userId;
    int titleId;
    int score;
    char comment[COMMENT_LEN];
} rating_t;

typedef struct {
    rating_t ratings[RATINGS_MAX_SIZE];
    int ratingsCount;
} ratingsData_t;

void createRating(rating_t *rating, int userId, int titleId, int score, const char *comment);

void printRating(rating_t *rating);

void rateTitleMenu(int userId, titlesData_t *titlesData, ratingsData_t *ratingsData);

void askForTitle(int *titleId, titlesData_t *titlesData, const int *userId, ratingsData_t *ratingsData);

void askForScore(int *score);

void askForComment(char comment[COMMENT_LEN]);

bool insertRating(rating_t *rating, ratingsData_t *ratingsData);

void getAllRatings(ratingsData_t *ratingsData);

#endif //RATING_PLATFORM_PROJECT_RATING_H
