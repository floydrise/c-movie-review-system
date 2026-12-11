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

void printUser(const user_t *user) {
    printf("\n*** USER ***\n");
    printf("ID: %d\n", user->id);
    printf("Name: %s\n", user->name);
    printf("Email: %s\n", user->email);
}

bool insertUser(user_t *user, user_t users[USERS_MAX_SIZE], int *userCount) {
    FILE *fp = fopen("../db/users.txt", "a");
    if (fp == NULL) {
        //! use fprintf() to print to the error stream
        fprintf(stderr, "ERROR: Could not open file users.txt!");
        fclose(fp);
        return false;
    }

    user->id = (*userCount > 0) ? users[*userCount - 1].id + 1 : 0;

    printf("Enter user name (prohibited character: '|'): ");
    //! use fgets() to prevent buffer overflow
    fgets(user->name, USER_NAME_LEN, stdin);
    //! remove trailing new line
    user->name[strcspn(user->name, "\n")] = 0;

    printf("Enter user email (prohibited character: '|'): ");
    fgets(user->email, USER_EMAIL_LEN, stdin);
    user->email[strcspn(user->email, "\n")] = 0;

    // verify email is unique
    for (int i = 0; i < *userCount; ++i) {
        if (strcmp(user->email, users[i].email) != 0) {
            fprintf(stderr, "ERROR: The email for the new user exists!");
            fclose(fp);
            return false;
        };
    }

    fprintf(fp, "%d|%s|%s\n", *userCount, user->name, user->email);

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
        const int result = fscanf(fptr, "%d|%99[^|\n]|%99[^|\n]s", &users[*userCount].id, users[*userCount].name,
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
