#ifndef RATING_PLATFORM_PROJECT_USER_H
#define RATING_PLATFORM_PROJECT_USER_H

#define USER_NAME_LEN 100
#define USER_EMAIL_LEN 100
#define USERS_MAX_SIZE 50

/**
 * @brief Represents a user record.
 *
 * Stores the user's unique identifier, username and email address.
 *
 * @param id Unique identifier assigned to the user.
 * @param name Username of the user.
 * @param email Email address of the user.
 */
typedef struct user {
    int id;
    char name[USER_NAME_LEN];
    char email[USER_EMAIL_LEN];
} user_t;

typedef struct usersData {
    user_t users[USERS_MAX_SIZE];
    int usersCount;
} usersData_t;

/**
 * @brief Initialise a user structure with the provided values.
 *
 * Assigns the user ID, username and email to the corresponding
 * members of the user structure. Ensures that the username and
 * email strings are null-terminated.
 *
 * @param user Pointer to the user structure to initialise.
 * @param id Unique identifier assigned to the user.
 * @param username Username to assign to the user.
 * @param email Email address to assign to the user.
 * @return Pointer to the initialised user structure.
 */
void createUser(user_t *user, int id, const char *username, const char *email);

/**
 * @brief Print a All users information to the standard output.
 *
 * Displays the user's ID, name and email address in a formatted
 * output.
 *
 * @param usersData Pointer to the user data to print.
 *
 */
void printAllUsers(const usersData_t *usersData);

/**
 * @brief Insert a new user into the DB (users.txt).
 *
 * Opens users.txt, asks the current user for the new details and inserts
 * them into the DB.It also confirms the email is unique, updates the users
 * array and the counter keeping track of the users.
 *
 * @param user Pointer to the new user.
 * @param usersData User records and their current count.
 * @return a boolean value
 */
bool insertUser(user_t *user, usersData_t *usersData);

/**
 * @brief Load user records from the database file into memory.
 *
 * Opens users.txt, reads user records and populates the provided
 * user data. Updates usersCount to reflect the number of successfully
 * loaded records.
 *
 * Stops reading when the end of the file is reached or USERS_MAX_SIZE
 * records have been loaded. Returns false if the file cannot be opened
 * or a record cannot be parsed correctly.
 *
 * @param usersData User data to populate with database records.
 * @return true if the records were loaded successfully, false otherwise.
 */
bool getAllUsers(usersData_t *usersData);


/**
 * @brief Delete a user from the database and memory.
 *
 * Searches for a user by their email address and removes them from the
 * users array by shifting the following records one position to the left.
 * Decreases usersCount and rewrites users.txt with the remaining users.
 *
 * @param usersData User data containing the loaded users.
 * @param userId ID of the user to delete.
 * @param email Email address of the user to delete.
 */

void deleteUser(usersData_t *usersData, int userId);
#endif //RATING_PLATFORM_PROJECT_USER_H
