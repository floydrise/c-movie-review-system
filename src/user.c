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

void printAllUsers(user_t users[USERS_MAX_SIZE], const int *userCount) {
    for (int i = 0; i < *userCount; i++) {
        user_t user = users[i];
        printf("\n*** USER ***\n");
        printf("ID: %d\n", user.id);
        printf("Name: %s\n", user.name);
        printf("Email: %s\n", user.email);
        printf("--------------------");
    }
}

void deleteUser(user_t users[USERS_MAX_SIZE], int userId, int *userCount) {

        // find the index of the user we want to delete
        int index = -1;
        for (int i = 0; i < *userCount; ++i) {
            if (users[i].id == userId) {
                index = i;
                break;
            }
        }

        // return early if we can't find the id
        if (index == -1) {
            printf("Something went wrong with finding the userId index");
            return;
        }

        // truncate titles array by coppying everything one step back
        for (int i = index; i < *userCount - 1; ++i) {
            users[i] = users[i + 1];
        }

        // decrease count
        (*userCount)--;

        // open file, if not return early and write to stderr
        FILE *fptr = fopen("../db/titles.txt", "w");
        if (fptr == nullptr) {
            fprintf(stderr, "Could not open titles.txt\n");
            return;
        }

        FILE *fp = fopen("../db/users.txt", "w");

        for (int i = 0; i < *userCount; i++) {
            fprintf(fp, "%d|%s|%s\n", users[i].id, users[i].name, users[i].email);
        }
        fclose(fp);
    }


bool insertUser(user_t *user, user_t users[USERS_MAX_SIZE], int *userCount) {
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
        for (int i = 0; i < *userCount; ++i) {
            if (users[i].id >= maxId) maxId = users[i].id + 1;

            if (strcmp(user->email, users[i].email) == 0) {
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

    users[*userCount] = *user;
    (*userCount)++;

    fclose(fp);
    return true;
}

bool getAllUsers(user_t users[USERS_MAX_SIZE], int *userCount) {
    FILE *fptr = fopen("../db/users.txt", "r");
    if (fptr == NULL) {
        fprintf(stderr, "ERROR: Could not open users.txt!");
        fclose(fptr);
        return false;
    }

    *userCount = 0;

    while (*userCount < USERS_MAX_SIZE) {
        const int result = fscanf(fptr, "%d|%99[^|\n]|%99[^|\n]", &users[*userCount].id, users[*userCount].name,
                                  users[*userCount].email);

        if (result == EOF) {
            printf("All good! Reached end of file.\n");
            break;
        }

        if (result != 3) {
            fprintf(stderr, "ERROR: Warning for user index %d in user.c from users.txt\n", *userCount);
            fclose(fptr);
            return false;
        }

        (*userCount)++;
    }

    fclose(fptr);
    return true;
}
