#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "../include/menus.h"
#include "../include/rating.h"
#include "../include/statistics.h"
#include "../include/title.h"
#include "../include/user.h"
#include "../include/utils.h"

void displayMainMenu(usersData_t *usersData, ratingsData_t *ratingsData, titlesData_t *titlesData) {
    int mode = 0;

    while (true) {
        printf("\n*** Main Menu ***\n");
        printf("1. Titles\n");
        printf("2. Reviews\n");
        printf("3. Statistics\n");
        printf("4. Management\n");
        printf("5. Exit\n");
        printf("Choose an option: ");

        const int result = scanf("%d", &mode);
        if (result == EOF) return;
        if (!clearBufferIntegers(result)) continue;

        switch (mode) {
            case 1:
                displayTitlesMenu(titlesData, ratingsData, usersData);
                break;
            case 2:
                displayRatingsMenu(usersData, ratingsData, titlesData);
                break;
            case 3:
                displayStatisticsMenu(titlesData, usersData, ratingsData);
                break;
            case 4: {
                user_t user = {0};
                title_t title = {0};
                displayAdministrationMenu(&user, usersData, &title, titlesData, ratingsData);
                break;
            }
            case 5:
                return;
            default:
                printf("Enter a number from 1 to 5.\n");
                break;
        }
    }
}

void displayTitlesMenu(titlesData_t *titlesData, ratingsData_t *ratingsData, usersData_t *usersData) {
    int mode = 0;

    while (true) {
        printf("\n*** Titles ***\n");
        printf("1. List all titles\n");
        printf("2. Search for titles\n");
        printf("3. List reviews of a title\n");
        printf("4. Back\n");
        printf("Choose an option: ");

        const int result = scanf("%d", &mode);
        if (result == EOF) return;
        if (!clearBufferIntegers(result)) continue;

        switch (mode) {
            case 1:
                if (titlesData->titlesCount == 0) {
                    printf("There are no titles to display.\n");
                }
                for (int i = 0; i < titlesData->titlesCount; ++i) {
                    printTitle(&titlesData->titles[i]);
                    printf("\n");
                }
                break;
            case 2:
                if (titlesData->titlesCount == 0) {
                    printf("There are no titles to search.\n");
                } else {
                    filterTitlesMenu(titlesData);
                }
                break;
            case 3:
                if (titlesData->titlesCount == 0) {
                    printf("There are no titles with reviews to display.\n");
                } else {
                    listTitlesRatings(titlesData, ratingsData, usersData);
                }
                break;
            case 4:
                return;
            default:
                printf("Enter a number from 1 to 4.\n");
                break;
        }
    }
}

void displayRatingsMenu(usersData_t *usersData, ratingsData_t *ratingsData, titlesData_t *titlesData) {
    if (usersData->usersCount == 0) {
        printf("There are no registered users.\n");
        return;
    }

    char email[USER_EMAIL_LEN];
    printf("Enter your email: ");
    if (fgets(email, sizeof(email), stdin) == NULL) return;
    if (strchr(email, '\n') == NULL) clearBuffer();
    email[strcspn(email, "\n")] = '\0';

    user_t *user = NULL;
    for (int i = 0; i < usersData->usersCount; ++i) {
        if (strcmp(email, usersData->users[i].email) == 0) {
            user = &usersData->users[i];
            break;
        }
    }

    if (user == NULL) {
        printf("No registered user found for that email.\n");
        return;
    }

    int mode = 0;
    while (true) {
        printf("\n*** Reviews ***\n");
        printf("1. Enter evaluation\n");
        printf("2. Delete my review\n");
        printf("3. Back\n");
        printf("Choose an option: ");

        const int result = scanf("%d", &mode);
        if (result == EOF) return;
        if (!clearBufferIntegers(result)) continue;

        switch (mode) {
            case 1:
                if (titlesData->titlesCount == 0) {
                    printf("There are no titles to rate.\n");
                } else if (ratingsData->ratingsCount >= RATINGS_MAX_SIZE) {
                    printf("The rating limit has been reached.\n");
                } else if (ratingsData->ratingsCount == 0) {
                    printf("Rating entry cannot proceed because the existing rating function does not handle an empty ratings list.\n");
                } else {
                    rateTitleMenu(user->id, titlesData, ratingsData);
                }
                break;
            case 2:
                deleteRating(ratingsData, user->id);
                break;
            case 3:
                return;
            default:
                printf("Enter a number from 1 to 3.\n");
                break;
        }
    }
}

void displayStatisticsMenu(titlesData_t *titlesData, usersData_t *usersData, ratingsData_t *ratingsData) {
    titleRatingStatistic_t statistics[TITLES_MAX_SIZE];
    printf("\n*** Statistics ***\n");
    printf("Average number of ratings per title: %.2f\n",
           calculateAverageRatingsPerTitle(titlesData, ratingsData));

    int topN = 0;
    while (topN <= 0) {
        printf("Enter N for the top N highest-rated titles: ");
        const int result = scanf("%d", &topN);
        if (result == EOF) return;
        if (!clearBufferIntegers(result)) continue;
        if (topN <= 0) printf("N must be greater than zero.\n");
    }

    int statisticCount = getTopRatedTitles(titlesData, ratingsData, topN, statistics, TITLES_MAX_SIZE);
    printf("\nTop highest-rated titles:\n");
    if (statisticCount == 0) printf("There are no rated titles.\n");
    for (int i = 0; i < statisticCount; ++i) {
        printTitle(&statistics[i].title);
        printf("Average rating: %.2f (%d ratings)\n\n", statistics[i].averageRating, statistics[i].ratingsCount);
    }

    statisticCount = getHighestRatedTitlePerGenre(titlesData, ratingsData, statistics, TITLES_MAX_SIZE);
    printf("Highest-rated title in each genre:\n");
    if (statisticCount == 0) printf("There are no rated titles.\n");
    for (int i = 0; i < statisticCount; ++i) {
        printTitle(&statistics[i].title);
        printf("Average rating: %.2f (%d ratings)\n\n", statistics[i].averageRating, statistics[i].ratingsCount);
    }

    const platformTotals_t totals = getPlatformTotals(titlesData, usersData, ratingsData);
    printf("Platform totals: %d titles, %d users, %d ratings.\n",
           totals.titlesCount, totals.usersCount, totals.ratingsCount);
}

void displayAdministrationMenu(user_t *user, usersData_t *usersData, title_t *title, titlesData_t *titlesData,
                               ratingsData_t *ratingsData) {
    const char correctPassword[] = "aaaa";
    char input[50];

    while (true) {
        printf("Enter administration password: ");
        if (fgets(input, sizeof(input), stdin) == NULL) return;
        if (strchr(input, '\n') == NULL) clearBuffer();
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, correctPassword) == 0) {
            printf("Access granted!\n");
            break;
        }
        printf("Wrong password!\n");
    }

    int mode = 0;
    while (true) {
        printf("\n*** Administration ***\n");
        printf("1. Insert title\n");
        printf("2. Delete title\n");
        printf("3. Insert user\n");
        printf("4. List users\n");
        printf("5. Delete user\n");
        printf("6. Back\n");
        printf("Choose an option: ");

        const int result = scanf("%d", &mode);
        if (result == EOF) return;
        if (!clearBufferIntegers(result)) continue;

        switch (mode) {
            case 1:
                if (titlesData->titlesCount >= TITLES_MAX_SIZE) {
                    printf("The title limit has been reached.\n");
                } else if (titlesData->titlesCount == 0) {
                    printf("A title cannot be inserted while the title list is empty using the existing insertTitle function.\n");
                } else {
                    insertTitle(title, titlesData);
                }
                break;
            case 2: {
                if (titlesData->titlesCount == 0) {
                    printf("There are no titles to delete.\n");
                    break;
                }
                int titleId = 0;
                printf("Enter title ID to delete: ");
                const int inputResult = scanf("%d", &titleId);
                if (inputResult == EOF) return;
                if (clearBufferIntegers(inputResult)) deleteTitleById(titlesData, titleId);
                break;
            }
            case 3:
                if (usersData->usersCount >= USERS_MAX_SIZE) {
                    printf("The user limit has been reached.\n");
                } else {
                    insertUser(user, usersData);
                }
                break;
            case 4:
                printAllUsers(usersData);
                break;
            case 5: {
                if (usersData->usersCount == 0) {
                    printf("There are no users to delete.\n");
                    break;
                }
                int userId = 0;
                printf("Enter user ID to delete: ");
                const int inputResult = scanf("%d", &userId);
                if (inputResult == EOF) return;
                if (clearBufferIntegers(inputResult)) deleteUser(usersData, userId, ratingsData);
                break;
            }
            case 6:
                return;
            default:
                printf("Enter a number from 1 to 6.\n");
                break;
        }
    }
}
