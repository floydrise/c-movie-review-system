#ifndef RATING_PLATFORM_PROJECT_RATING_H
#define RATING_PLATFORM_PROJECT_RATING_H

#define COMMENT_LEN 100
#define RATINGS_MAX_SIZE 200

typedef struct titlesData titlesData_t;

typedef struct rating {
    int userId;
    int titleId;
    int score;
    char comment[COMMENT_LEN];
} rating_t;

typedef struct ratingsData {
    rating_t ratings[RATINGS_MAX_SIZE];
    int ratingsCount;
} ratingsData_t;

void createRating(rating_t *rating, int userId, int titleId, int score, const char *comment);

void printRating(rating_t *rating);

void rateTitleMenu(int userId, titlesData_t *titlesData, ratingsData_t *ratingsData);

void askForScore(int *score);

void askForComment(char comment[COMMENT_LEN]);

// insert format: userId|titleId|score|comment
bool insertRating(rating_t *rating, ratingsData_t *ratingsData);

void getAllRatings(ratingsData_t *ratingsData);

void deleteRating(ratingsData_t *ratingsData,int userId);

#endif //RATING_PLATFORM_PROJECT_RATING_H
