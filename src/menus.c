#include <stdio.h>
#include <string.h>
#include "../include/menus.h"
#include "../include/utils.h"
#include "../include/title.h"
#include <stdlib.h>


void displayMainMenu() {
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

        clearBuffer(result);

        switch (mode) {
            case 1:
                displayTitlesMenu();
                return;

            case 2:
                displayRatingsMenu();
                return;

            case 3:
                displayStatisticsMenu();
                return;

            case 4: displayAdministrationMenu();
                return;

            case 5:
                exit(0);

            default: printf("Invalid input. Please enter a number from 1 to 5!\n");
        }
    } while (mode >= 1 && mode <= 5);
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
        clearBuffer(result);
    } while (mode >= 1 && mode <= 4);
}


void displayRatingsMenu() {
    // TODO: [email identification] the program asks for the user's email address
    int mode = 0;
    do {
        printf("\n*** Ratings ***\n");
        printf("1. Enter evaluation\n");
        printf("2. Delete my review\n");
        printf("3. Back\n");

        int result = scanf("%d", &mode);
        clearBuffer(result);
    } while (mode >= 1 && mode <= 3);
}

void displayStatisticsMenu() {
    printf("\n*** Statistics Menu ***\n");
    // TODO: Everything
}

void displayAdministrationMenu() {
    int mode = 0;
    char input[50];
    char correctPassword[5] = "aaaa";
    do {
        printf("Enter password:");
        scanf("%4s", input);

        // Clear the invalid characters from the input buffer until newline
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (strcmp(input, correctPassword) == 0) {
            printf("Access granted!");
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
        clearBuffer(result);
    } while (mode >= 1 && mode <= 6);
}
