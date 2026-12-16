#include "../include/user.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void createUser(user_t *user, const int id, const char *username, const char *email) {
    user->id = id;

    strncpy(user->name, username, USER_NAME_LEN - 1);
    user->name[USER_NAME_LEN - 1] = '\0';

    strncpy(user->email, email, USER_EMAIL_LEN - 1);
    user->email[USER_EMAIL_LEN - 1] = '\0';
}

void printAllUsers(const usersData_t *usersData) {
    for (int i = 0; i < usersData->usersCount; i++) {
        user_t user = usersData->users[i];
        printf("\n*** USER ***\n");
        printf("ID: %d\n", user.id);
        printf("Name: %s\n", user.name);
        printf("Email: %s\n", user.email);
        printf("--------------------");
    }
}

void deleteUser(usersData_t *usersData, const int userId, ratingsData_t *ratingsData) {
    // find the index of the user we want to delete
    int index = -1;
    for (int i = 0; i < usersData->usersCount; ++i) {
        if (usersData->users[i].id == userId) {
            index = i;
            break;
        }
    }

    // return early if we can't find the id
    if (index == -1) {
        printf("Something went wrong with finding the userId index\n");
        return;
    }

    // truncate users array by coppying everything one step back
    for (int i = index; i < usersData->usersCount - 1; ++i) {
        usersData->users[i] = usersData->users[i + 1];
    }

    // decrease count
    usersData->usersCount--;

    // delete all reviews by this user
    while (true) {
        int ratingIndex = -1;
        for (int i = 0; i < ratingsData->ratingsCount; ++i) {
            rating_t *currentRating = &ratingsData->ratings[i];
            if (currentRating->userId == userId) {
                ratingIndex = i;
            }
        }

        if (ratingIndex == -1) {
            break;
        }
        for (int i = ratingIndex; i < ratingsData->ratingsCount - 1; ++i) {
            ratingsData->ratings[i] = ratingsData->ratings[i + 1];
        }
        (ratingsData->ratingsCount)--;
    }


    // open file, if not return early and write to stderr
    FILE *fpUsers = fopen("../db/users.txt", "w");

    if (fpUsers == nullptr) {
        fprintf(stderr, "Could not open users.txt\n");
        return;
    }

    for (int i = 0; i < usersData->usersCount; i++) {
        fprintf(fpUsers, "%d|%s|%s\n", usersData->users[i].id, usersData->users[i].name,
                usersData->users[i].email);
    }
    fclose(fpUsers);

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


bool insertUser(user_t *user, usersData_t *usersData) {
    FILE *fp = fopen("../db/users.txt", "a");
    if (fp == NULL) {
        //! use fprintf() to print to the error stream
        fprintf(stderr, "ERROR: Could not open file users.txt!");
        return false;
    }

    int maxId = 0;
    printf("Enter user email (prohibited character: '|'): ");
    fgets(user->email, USER_EMAIL_LEN, stdin);
    user->email[strcspn(user->email, "\n")] = 0;

    // verify email is unique
    bool emailExists = false;
    do {
        emailExists = false;
        for (int i = 0; i < usersData->usersCount; ++i) {
            if (usersData->users[i].id >= maxId) maxId = usersData->users[i].id + 1;

            if (strcmp(user->email, usersData->users[i].email) == 0) {
                fprintf(stderr, "ERROR: The email for the new user exists! Try another one: ");
                emailExists = true;
                fgets(user->email, USER_EMAIL_LEN, stdin);
                user->email[strcspn(user->email, "\n")] = 0;
            }
        }
    } while (emailExists);


    printf("Enter user name (prohibited character: '|'): ");
    //! use fgets() to prevent buffer overflow
    fgets(user->name, USER_NAME_LEN, stdin);
    //! remove trailing new line
    user->name[strcspn(user->name, "\n")] = 0;


    user->id = maxId;
    fprintf(fp, "%d|%s|%s\n", user->id, user->name, user->email);

    usersData->users[usersData->usersCount] = *user;
    usersData->usersCount++;

    fclose(fp);
    return true;
}

bool getAllUsers(usersData_t *usersData) {
    FILE *fptr = fopen("../db/users.txt", "r");
    if (fptr == NULL) {
        fprintf(stderr, "ERROR: Could not open users.txt!");
        fclose(fptr);
        return false;
    }

    usersData->usersCount = 0;

    while (usersData->usersCount < USERS_MAX_SIZE) {
        const int result = fscanf(fptr, "%d|%99[^|\n]|%99[^|\n]", &usersData->users[usersData->usersCount].id,
                                  usersData->users[usersData->usersCount].name,
                                  usersData->users[usersData->usersCount].email);

        if (result == EOF) {
            break;
        }

        if (result != 3) {
            fprintf(stderr, "ERROR: Warning for user index %d in user.c from users.txt\n", usersData->usersCount);
            fclose(fptr);
            return false;
        }

        usersData->usersCount++;
    }

    fclose(fptr);
    return true;
}
