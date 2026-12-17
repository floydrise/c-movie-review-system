#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/utils.h"
#include "../include/rating.h"
#include "../include/title.h"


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

void askForScore(int *score) {
    while (*score < 1 || *score > 5) {
        printf("Insert score (1 - 5): ");
        int res = scanf("%d", score);
        if (!clearBufferIntegers(res)) {
            continue;
        }
        if (*score < 1 || *score > 5) printf("Score should be between 1 and 5. Try again\n");
    }
}

void askForComment(char comment[COMMENT_LEN]) {
    printf("Enter a comment (forbidden character '|'): ");
    fgets(comment, COMMENT_LEN,stdin);
    comment[strcspn(comment, "\n")] = 0;
}

bool insertRating(rating_t *rating, ratingsData_t *ratingsData) {
    FILE *fptr = fopen("../db/ratings.txt", "a");

    if (fptr == nullptr) {
        printf("Could not open ratings.txt!");
        return false;
    }

    fprintf(fptr, "%d|%d|%d|%s\n", rating->userId, rating->titleId, rating->score, rating->comment);
    ratingsData->ratings[ratingsData->ratingsCount] = *rating;
    (ratingsData->ratingsCount)++;

    return true;
}

void rateTitleMenu(const int userId, titlesData_t *titlesData, ratingsData_t *ratingsData) {
    int titleId;
    int score;
    char comment[COMMENT_LEN];


    bool exitLoop = false;
    while (true) {
        askForTitle(&titleId, titlesData);
        for (int i = 0; i < ratingsData->ratingsCount; ++i) {
            if (userId == ratingsData->ratings[i].userId && titleId == ratingsData->ratings[i].titleId) {
                printf("You've already written a review for this title! Try another one!\n");
                exitLoop = false;
                break;
            }
            exitLoop = true;
        }

        if (exitLoop) break;
    }
    askForScore(&score);
    askForComment(comment);

    rating_t rating;
    createRating(&rating, userId, titleId, score, comment);

    if (insertRating(&rating, ratingsData)) {
        printf("Score successfully added!\n");
    } else {
        fprintf(stderr, "An error occurred in rateTitleMenu()\n");
    }
}

void getAllRatings(ratingsData_t *ratingsData) {
    FILE *fptr = fopen("../db/ratings.txt", "r");

    if (fptr == nullptr) {
        fprintf(stderr, "Could not open ratings.txt!");
        return;
    }

    ratingsData->ratingsCount = 0;

    while (ratingsData->ratingsCount < RATINGS_MAX_SIZE) {
        rating_t *currentRating = &ratingsData->ratings[ratingsData->ratingsCount];

        const int result = fscanf(
            fptr,
            "%d|%d|%d|%99[^|\n]",
            &currentRating->userId,
            &currentRating->titleId,
            &currentRating->score,
            currentRating->comment);

        if (result == EOF) {
            break;
        }

        if (result != 4) {
            fprintf(
                stderr, "ERROR: Warning for user index %d in user.c from users.txt\nCould not read complete file input",
                ratingsData->ratingsCount);
            fclose(fptr);
            return;
        }

        (ratingsData->ratingsCount)++;
    }

    fclose(fptr);
}

void deleteRating(ratingsData_t *ratingsData, int userId) {
    bool found = false;
    for (int i = 0; i < ratingsData->ratingsCount; i++) {
        if (ratingsData->ratings[i].userId == userId) {
            printf("*** Rating:***\n");
            printf("Title ID: %d\n", ratingsData->ratings[i].titleId);
            printf("Score: %d\n", ratingsData->ratings[i].score);
            printf("Comment: %s\n", ratingsData->ratings[i].comment);
            printf("--------------------\n");
            found = true;
        }
    }

    if (found == false) {
        printf("You have no ratings!\n");
        return;
    }

    int foundIndex = -1;
    do {
        printf("Enter title id to delete its rating:\n");
        int titleId;
        int res = scanf("%d", &titleId);
        clearBufferIntegers(res);
        for (int i = 0; i < ratingsData->ratingsCount; i++) {
            rating_t *currentRating = &ratingsData->ratings[i];
            if (currentRating->titleId == titleId) {
                foundIndex = i;
            }
        }
        if (foundIndex==-1) {
            printf("Review for this title is not found!\n");
        }
    }while (foundIndex==-1);

    for (int i=foundIndex;i<ratingsData->ratingsCount;i++) {
        ratingsData->ratings[i]=ratingsData->ratings[i+1];
    }
    printf("RATING DELETED!\n");
    (ratingsData->ratingsCount)--;

    //Update ratings file
    FILE *fpRatings = fopen("../db/ratings.txt", "w");

    if (fpRatings == nullptr) {
        fprintf(stderr, "Could not open ratings.txt\n");
        return;
    }

    for (int i = 0; i < ratingsData->ratingsCount; i++) {
        rating_t *currentRating = &ratingsData->ratings[i];
        fprintf(fpRatings, "%d|%d|%d|%s\n", currentRating->userId, currentRating->titleId, currentRating->score,
                currentRating->comment);
    }
    fclose(fpRatings);

}
