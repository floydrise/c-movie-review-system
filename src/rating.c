#include "../include/rating.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/utils.h"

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

void askForTitle(int *titleId, titlesData_t *titlesData, const int *userId, ratingsData_t *ratingsData) {
    printf("\n***Here's a list of all the titles ***\n");
    int ids[titlesData->titlesCount];
    for (int i = 0; i < titlesData->titlesCount; ++i) {
        printTitle(&titlesData->titles[i]);
        ids[i] = titlesData->titles[i].id;
        printf("\n");
    }

    while (true) {
        printf("Which title do you want to review (write ID number): ");
        int res = scanf("%d", titleId);

        if (!clearBufferIntegers(res)) continue;

        // affirm id exists https://www.geeksforgeeks.org/c/how-to-use-bsearch-with-array-in-c/
        const void *foundElement = bsearch(titleId, ids, titlesData->titlesCount, sizeof(int), compareInts);

        if (foundElement != nullptr) {
            bool exitLoop = false;
            for (int i = 0; i < ratingsData->ratingsCount; ++i) {
                if (*userId == ratingsData->ratings[i].userId && *titleId == ratingsData->ratings[i].titleId) {
                    printf("You've already written a review for this title! Try another one!\n");
                    exitLoop = true;
                    break;
                }
            }

            if (exitLoop) continue;
            break;
        }

        printf("This ID does not exist. Try again!\n");
    }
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

    askForTitle(&titleId, titlesData, &userId, ratingsData);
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
