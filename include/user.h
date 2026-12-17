#ifndef RATING_PLATFORM_PROJECT_USER_H
#define RATING_PLATFORM_PROJECT_USER_H

#define USER_NAME_LEN 100
#define USER_EMAIL_LEN 100
#define USERS_MAX_SIZE 50
#include "rating.h"

// Stores a user's ID, username, and email address.
typedef struct user {
    int id;
    char name[USER_NAME_LEN];
    char email[USER_EMAIL_LEN];
} user_t;

// Holds the platform's users and their count.
typedef struct usersData {
    user_t users[USERS_MAX_SIZE];
    int usersCount;
} usersData_t;

// Initialises a user with an ID, username, and email address.
void createUser(user_t *user, int id, const char *username, const char *email);

// Prints the details of every loaded user.
void printAllUsers(const usersData_t *usersData);

// Prompts for a user and saves the record if its email is unique.
bool insertUser(user_t *user, usersData_t *usersData);

// Loads user records from the database into memory.
bool getAllUsers(usersData_t *usersData);


// Removes a user and their ratings from the database and memory.
void deleteUser(usersData_t *usersData, int userId, ratingsData_t *ratingsData);
#endif //RATING_PLATFORM_PROJECT_USER_H
