#ifndef RATING_PLATFORM_PROJECT_RATING_H
#define RATING_PLATFORM_PROJECT_RATING_H

#define COMMENT_LEN 100
#define RATINGS_MAX_SIZE 200

typedef struct titlesData titlesData_t;

// Stores a user's score and comment for a title.
typedef struct rating {
    int userId;
    int titleId;
    int score;
    char comment[COMMENT_LEN];
} rating_t;

// Holds the platform's ratings and their count.
typedef struct ratingsData {
    rating_t ratings[RATINGS_MAX_SIZE];
    int ratingsCount;
} ratingsData_t;

// Initialises a rating with the supplied user, title, score, and comment.
void createRating(rating_t *rating, int userId, int titleId, int score, const char *comment);

// Prints a rating's details.
void printRating(rating_t *rating);

// Prompts a user to select a title and submit a rating.
void rateTitleMenu(int userId, titlesData_t *titlesData, ratingsData_t *ratingsData);

// Prompts for a score in the accepted range.
void askForScore(int *score);

// Prompts for a rating comment.
void askForComment(char comment[COMMENT_LEN]);

// Saves a rating to the database and in-memory collection.
bool insertRating(rating_t *rating, ratingsData_t *ratingsData);

// Loads ratings from the database into memory.
void getAllRatings(ratingsData_t *ratingsData);

// Removes a user's rating from the database and memory.
void deleteRating(ratingsData_t *ratingsData,int userId);

#endif //RATING_PLATFORM_PROJECT_RATING_H
