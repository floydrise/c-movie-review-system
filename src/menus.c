#include <stdio.h>
#include <string.h>
#include "../include/menus.h"
#include "../include/utils.h"
#include "../include/title.h"
#include <stdlib.h>


void displayMainMenu() {
    //TODO make it pass variables
    int mode = 0;

    do {
        printf("\n*** Main Menu ***\n");
        printf("1. Titles\n");
        printf("2. Ratings\n");
        printf("3. Statistics\n");
        printf("4. Management\n");
        printf("5. Exit\n");
        printf("Choose an option from the Menu: \n");
        int result = scanf("%d", &mode);
        clearBufferIntegers(result);

        switch (mode) {
            case 1:
                displayTitlesMenu();
                return;

            // case 2:
            //     displayRatingsMenu();
            //     return;

            case 3:
                displayStatisticsMenu();
                return;
            //TODO displayAdministrationMenu() needs passed variable
            //case 4: displayAdministrationMenu();
            //  return;

            case 5:
                exit(0);

            default: printf("Enter a number from 1 to 5!\n");
        }
    } while (mode < 1 || mode > 5);
}

void displayTitlesMenu() {
    int mode = 0;
    do {
        printf("\n*** Titles ***\n");
        printf("1. List all titles\n");
        printf("2. Search for titles\n");
        printf("3. List reviews of a title\n");
        printf("4. Back\n");
        int result = scanf("%d", &mode);
        clearBufferIntegers(result);
    } while (mode < 1 || mode > 4);
}


void displayRatingsMenu(usersData_t *usersData, ratingsData_t *ratingsData, titlesData_t *titlesData) {
    // TODO: [email identification] the program asks for the user's email address
    int found = false;
    char email[50];
    user_t *user;

    do {
        printf("Enter your email: ");
        scanf("%49[^\n]", email);
        clearBuffer();

        for (int i = 0; i < usersData->usersCount; i++) {
            if (strcmp(email, usersData->users[i].email) == 0) {
                found = true;
                user = &usersData->users[i];
                break;
            }
        }

        if (!found) {
            printf("No user found!\n");
        }
    } while (found == false);

    printf("Welcome!\n");

    int mode = 0;
    do {
        printf("\n*** Ratings ***\n");
        printf("1. Enter evaluation\n");
        printf("2. Delete my review\n");
        printf("3. Back\n");

        int result = scanf("%d", &mode);
        clearBufferIntegers(result);
    } while (mode < 1 || mode > 3);

    switch (mode) {
        case 1: rateTitleMenu(user->id, titlesData, ratingsData);
            break;
        case 2: deleteRating(ratingsData, user->id);
            break;
        case 3: displayMainMenu();
    }
}


void displayStatisticsMenu() {
    printf("\n*** Statistics Menu ***\n");
    // TODO: Everything
}

void displayAdministrationMenu(user_t *u, usersData_t *usersData, title_t *t, titlesData_t *titlesData,
                               ratingsData_t *ratingsData) {
    int mode = 0;
    char input[50];

    char correctPassword[5] = "aaaa";

    do {
        printf("Enter password:");
        scanf(" %49[^\n]", input);

        // Clear the invalid characters from the input buffer until newline
        clearBuffer();

        if (strcmp(input, correctPassword) == 0) {
            printf("Access granted!\n");
        } else {
            printf("Wrong password!\n");
        }
    } while (strcmp(input, correctPassword) != 0);


    do {
        printf("\n*** Administration ***\n");
        printf("1. Insert title\n");
        printf("2. Delete title\n");
        printf("3. Insert user\n");
        printf("4. List users\n");
        printf("5. Delete user\n");
        printf("6. Back\n");

        int result = scanf("%d", &mode);
        clearBufferIntegers(result);
        int titlesId, userId;
        switch (mode) {
            case 1:
                insertTitle(t, titlesData);
                break;
            case 2:
                printf("Enter title's ID to delete it:\n");
                clearBufferIntegers(scanf("%d", &titlesId));
                deleteTitleById(titlesData, titlesId);
                break;
            case 3:
                insertUser(u, usersData);
                break;
            case 4:
                printAllUsers(usersData);
                break;
            case 5:
                printf("Enter user's ID to delete it:\n");
                clearBufferIntegers(scanf("%d", &userId));
                deleteUser(usersData, userId, ratingsData);
                break;
            case 6:
                displayMainMenu();
                return;
            default:
                printf("An error in menus.c\n");
                break;
        }
        mode = 0;
    } while (mode < 1 || mode > 6);
}
