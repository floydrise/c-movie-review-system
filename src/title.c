#include "../include/title.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../include/rating.h"
#include "../include/user.h"
#include "../include/utils.h"

void createTitle(title_t *t, const int id, const char *name, const titleType type, const int releaseYear,
                 const char *genre,
                 const char *director,
                 const int duration) {
    t->id = id;

    /*
     * Useing strncpy to prevent buffer overflow and undefined behaviour
     * More info on: https://www.geeksforgeeks.org/c/strncpy-function-in-c/
     */
    strncpy(t->name, name, TITLE_NAME_LEN - 1);
    t->name[TITLE_NAME_LEN - 1] = '\0'; // Null-terminate the copied string

    t->type = type;
    t->releaseYear = releaseYear;

    strncpy(t->genre, genre, TITLE_GENRE_LEN - 1);
    t->genre[TITLE_GENRE_LEN - 1] = '\0';

    strncpy(t->director, director, TITLE_DIRECTOR_LEN - 1);
    t->director[TITLE_DIRECTOR_LEN - 1] = '\0';

    t->duration = duration;
}

void printTitle(const title_t *t) {
    printf("ID: %d\n", t->id);
    printf("Name: %s\n", t->name);
    printf("Type: %s\n", t->type == typeMovie ? "Movie" : "Series");
    printf("Release year: %d\n", t->releaseYear);
    printf("Genre: %s\n", t->genre);
    printf("Director: %s\n", t->director);
    printf("Duration: %d %s\n", t->duration, t->type == typeMovie ? "minutes" : "episodes");
}

bool insertTitle(title_t *t, titlesData_t *titlesData) {
    int res;
    int mode = 0;

    // open file
    FILE *fptr = fopen("../db/titles.txt", "a");

    // assert file opened properly
    if (fptr == NULL) {
        fprintf(stderr, "Could not open titles.txt");
        return false;
    }

    // handle ID
    t->id = titlesData->titles[titlesData->titlesCount - 1].id + 1;

    bool exists = false;
    while (true) {
        // handle title name
        {
            printf("Enter title name (prohibited character: '|'): ");
            //! use fgets() to prevent buffer overflow
            fgets(t->name, TITLE_NAME_LEN, stdin);
            //! remove trailing new line
            t->name[strcspn(t->name, "\n")] = 0;
        }

        // handle type (movie/series)
        {
            do {
                printf("Select title type\n");
                printf("1. Movie\n");
                printf("2. Series\n");
                printf("Choice: ");

                res = scanf("%d", &mode);
                clearBufferIntegers(res);
            } while (res != 1 || mode < 1 || mode > 2);

            t->type = mode == 1 ? typeMovie : typeSeries;
        }

        // handle release year
        {
            // get current year
            // more info on: https://www.w3schools.com/c/c_date_time.php
            // example 2 used
            const time_t now = time(nullptr);
            const struct tm *localNow = localtime(&now);
            const int currentYear = localNow->tm_year + 1900;

            int inReleaseYear = 0;

            do {
                printf("Enter release year (1900 - %d): ", currentYear);

                res = scanf("%d", &inReleaseYear);
                clearBufferIntegers(res);

                if (res == 1 && (inReleaseYear < 1900 || inReleaseYear > currentYear)) {
                    printf("Invalid input! Should be between 1900 and %d\n", currentYear);
                }
            } while (res != 1 || inReleaseYear < 1900 || inReleaseYear > currentYear);

            t->releaseYear = inReleaseYear;
        }

        for (int i = 0; i < titlesData->titlesCount; ++i) {
            const title_t *currentTitle = &titlesData->titles[i];
            if (strcmp(currentTitle->name, t->name) == 0 && currentTitle->releaseYear == t->releaseYear) {
                printf("\nA title like this already exists! Try creating another one.\n\n");
                exists = true;
                break;
            }
        }

        if (exists) {
            exists = false;
            continue;
        };

        // handle genre
        {
            printf("Enter genre: ");
            fgets(t->genre, TITLE_GENRE_LEN, stdin);
            //! remove trailing new char
            t->genre[strcspn(t->genre, "\n")] = 0;
        }

        // handle director
        {
            printf("Enter director: ");
            fgets(t->director, TITLE_DIRECTOR_LEN, stdin);
            t->director[strcspn(t->director, "\n")] = 0;
        }

        // handle duration (if movie - minutes, else if series - episodes)
        {
            do {
                printf("Enter duration (number): ");

                res = scanf("%d", &t->duration);
                clearBufferIntegers(res);

                if (res == 1 && t->duration <= 0) {
                    printf("Duration must be greater than zero!\n");
                }
            } while (res != 1 || t->duration <= 0);
        }


        break;
    }


    // write to titles.txt
    fprintf(fptr, "%d|%s|%s|%d|%s|%s|%d\n",
            t->id,
            t->name,
            t->type == typeMovie ? "movie" : "series",
            t->releaseYear,
            t->genre,
            t->director,
            t->duration);

    // add to array
    titlesData->titles[titlesData->titlesCount] = *t;

    titlesData->titlesCount++;

    fclose(fptr);

    return true;
}

void getAllTitles(titlesData_t *titlesData) {
    FILE *fptr = fopen("../db/titles.txt", "r");

    if (fptr == nullptr) {
        fprintf(stderr, "Could not open titles.txt");
        return;
    };

    titlesData->titlesCount = 0;
    char buffer[8];

    while (titlesData->titlesCount < TITLES_MAX_SIZE) {
        title_t *currentTitle = &titlesData->titles[titlesData->titlesCount];
        const int result = fscanf(
            fptr,
            "%d|%99[^|\n]|%7[^|\n]|%d|%49[^|\n]|%99[^|\n]|%d",
            &currentTitle->id,
            currentTitle->name,
            buffer,
            &currentTitle->releaseYear,
            currentTitle->genre,
            currentTitle->director,
            &currentTitle->duration
        );

        currentTitle->type = strcmp(buffer, "movie") == 0 ? typeMovie : typeSeries;

        if (result == EOF) {
            break;
        }

        if (result != 7) {
            fprintf(
                stderr, "ERROR: Warning for user index %d in user.c from users.txt\nCould not read complete file input",
                titlesData->titlesCount);
            fclose(fptr);
            return;
        }

        titlesData->titlesCount++;
    }

    fclose(fptr);
}

void deleteTitleById(titlesData_t *titlesData, const int titleId) {
    // find the index of the title we want to delete
    int index = -1;
    for (int i = 0; i < titlesData->titlesCount; ++i) {
        if (titlesData->titles[i].id == titleId) {
            index = i;
            break;
        }
    }

    // return early if we can't find the id
    if (index == -1) {
        printf("Something went wrong with finding the titleId index");
        return;
    }

    // truncate titles array by coppying everything one step back
    for (int i = index; i < titlesData->titlesCount - 1; ++i) {
        titlesData->titles[i] = titlesData->titles[i + 1];
    }

    // decrease count
    titlesData->titlesCount--;

    // open file, if not return early and write to stderr
    FILE *fptr = fopen("../db/titles.txt", "w");
    if (fptr == nullptr) {
        fprintf(stderr, "Could not open titles.txt\n");
        return;
    }

    // overwrite the information
    for (int i = 0; i < titlesData->titlesCount; ++i) {
        title_t *currentTitle = &titlesData->titles[i];
        fprintf(fptr, "%d|%s|%s|%d|%s|%s|%d\n",
                currentTitle->id,
                currentTitle->name,
                currentTitle->type == typeMovie ? "movie" : "series",
                currentTitle->releaseYear,
                currentTitle->genre,
                currentTitle->director,
                currentTitle->duration);
    }

    fclose(fptr);
}

bool askForTitle(int *titleId, const titlesData_t *titlesData) {
    int ids[titlesData->titlesCount];
    for (int i = 0; i < titlesData->titlesCount; ++i) {
        ids[i] = titlesData->titles[i].id;
    }

    while (true) {
        printf("Which title are you interested in (write ID number): ");
        int res = scanf("%d", titleId);

        if (!clearBufferIntegers(res)) continue;

        // affirm id exists https://www.geeksforgeeks.org/c/how-to-use-bsearch-with-array-in-c/
        const void *foundElement = bsearch(titleId, ids, titlesData->titlesCount, sizeof(int), compareInts);

        if (foundElement != nullptr) {
            return true;
        }
        printf("This ID does not exist. Try again!\n");
    }
}

void listTitlesRatings(titlesData_t *titlesData, const ratingsData_t *ratingsData, usersData_t *userData) {
    int countTitleReviews = 0;
    // hold the title id
    int titleId;
    // ask for user input
    askForTitle(&titleId, titlesData);
    // pointer to the name of the title
    char *titleName = nullptr;
    // get the title name
    for (int i = 0; i < titlesData->titlesCount; ++i) {
        if (titleId == titlesData->titles[i].id) {
            titleName = titlesData->titles[i].name;
            break;
        }
    }

    printf("Title: %s\n~~~~~~~~~~~~~~~~~~~~~~~~~\n", titleName);

    for (int i = 0; i < ratingsData->ratingsCount; ++i) {
        const rating_t *currentRating = &ratingsData->ratings[i];
        if (currentRating->titleId == titleId) {
            // find the reviewer's name
            for (int j = 0; j < userData->usersCount; ++j) {
                user_t *currentUser = &userData->users[j];
                if (currentRating->userId == currentUser->id) {
                    printf("Reviewer: %s\n", currentUser->name);
                    break;
                }
            }

            printf("Score: %d\n", currentRating->score);
            printf("Comment: %s\n", currentRating->comment);
            printf("\n");
            countTitleReviews++;
        }
    }
    if (countTitleReviews == 0) printf("No reviews were found. Try another title.\n");
}

void searchTitleByGenre(const titlesData_t *titlesData) {
    char genreInput[TITLE_GENRE_LEN];
    int counter = 0;
    char exit = 0;

    while (exit != 'n') {
        printf("What genre are you interested in: ");
        scanf("%s", genreInput);
        clearBuffer();

        printf("The following titles have genre %s\n", genreInput);
        printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

        for (int i = 0; i < titlesData->titlesCount; ++i) {
            if (strcmp(genreInput, titlesData->titles[i].genre) == 0) {
                printTitle(&titlesData->titles[i]);
                ++counter;
            }
        }
        if (counter == 0) printf("Could not find titles with this genre ...\n");
        while (true) {
            printf("Do you want to try again (y/n): ");
            scanf("%c", &exit);
            clearBuffer();
            if (exit == 'y' || exit == 'n') break;
        }
    }
}

void searchTitleByType(titlesData_t *titlesData) {
    char typeInput[7];
    char exit = 0;
    while (exit != 'n') {
        printf("What type are you interested in (movie/series): ");
        scanf("%s", typeInput);
        clearBuffer();

        printf("\nTitles with the type %s\n", typeInput);
        printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\n");

        if (strcmp(typeInput, "movie") != 0 && strcmp(typeInput, "series") != 0) {
            printf("Input should be 'movie' or 'series'!\n");
            continue;
        }

        if (strcmp(typeInput, "movie") == 0) {
            for (int i = 0; i < titlesData->titlesCount; ++i) {
                title_t *currentTitle = &titlesData->titles[i];
                if (currentTitle->type == typeMovie) {
                    printTitle(currentTitle);
                    printf("\n");
                }
            }
        }

        if (strcmp(typeInput, "series") == 0) {
            for (int i = 0; i < titlesData->titlesCount; ++i) {
                title_t *currentTitle = &titlesData->titles[i];
                if (currentTitle->type == typeSeries) {
                    printTitle(currentTitle);
                    printf("\n");
                }
            }
        }

        while (true) {
            printf("Do you want to look for another type (y/n): ");
            scanf("%c", &exit);
            clearBuffer();
            if (exit == 'y' || exit == 'n') break;
        }
    }
}

void searchTitleByYear(const titlesData_t *titlesData) {
    const time_t now = time(nullptr);
    const struct tm *localNow = localtime(&now);
    const int currentYear = localNow->tm_year + 1900;
    int inputYear = 0;
    char exit = 0;

    while (exit != 'n') {
        printf("Input release year: ");
        int res = scanf("%d", &inputYear);
        if (!clearBufferIntegers(res)) {
            continue;
        }

        if (inputYear < 1900 || inputYear > currentYear) {
            printf("Release year should be between 1900 and %d. Try again!\n", currentYear);
            continue;
        }

        printf("Titles released in %d\n", inputYear);
        printf("~~~~~~~~~~~~~~~~~~~~~~~~~\n");

        for (int i = 0; i < titlesData->titlesCount; ++i) {
            const title_t *currentTitle = &titlesData->titles[i];
            if (currentTitle->releaseYear == inputYear) {
                printTitle(currentTitle);
                printf("\n");
            }
        }

        while (true) {
            printf("Do you want to look for another release year (y/n): ");
            scanf("%c", &exit);
            clearBuffer();
            if (exit == 'y' || exit == 'n') break;
        }
    }
}

void searchTitleByAll(const titlesData_t *titlesData) {
    const time_t now = time(nullptr);
    const struct tm *localNow = localtime(&now);
    const int currentYear = localNow->tm_year + 1900;
    char genreInput[TITLE_GENRE_LEN];
    char typeInput[7];
    char exit = 0;

    while (exit != 'n') {
        printf("What genre are you interested in: ");
        scanf(" %49[^\n]", genreInput);
        clearBuffer();

        printf("What type are you interested in (movie/series): ");
        scanf("%6s", typeInput);
        clearBuffer();

        if (strcmp(typeInput, "movie") != 0 && strcmp(typeInput, "series") != 0) {
            printf("Input should be 'movie' or 'series'!\n");
            continue;
        }

        int inputYear = 0;
        printf("Input release year: ");
        const int result = scanf("%d", &inputYear);
        if (!clearBufferIntegers(result)) continue;

        if (inputYear < 1900 || inputYear > currentYear) {
            printf("Release year should be between 1900 and %d. Try again!\n", currentYear);
            continue;
        }

        printf("Titles matching genre %s, type %s, and release year %d\n", genreInput, typeInput, inputYear);
        printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

        int counter = 0;
        const titleType inputType = strcmp(typeInput, "movie") == 0 ? typeMovie : typeSeries;
        for (int i = 0; i < titlesData->titlesCount; ++i) {
            const title_t *currentTitle = &titlesData->titles[i];
            if (strcmp(currentTitle->genre, genreInput) == 0 && currentTitle->type == inputType &&
                currentTitle->releaseYear == inputYear) {
                printTitle(currentTitle);
                printf("\n");
                ++counter;
            }
        }

        if (counter == 0) printf("Could not find titles matching all filters ...\n");

        while (true) {
            printf("Do you want to search again (y/n): ");
            scanf("%c", &exit);
            clearBuffer();
            if (exit == 'y' || exit == 'n') break;
        }
    }
}

void filterTitlesMenu(titlesData_t *titlesData) {
    printf("1. Search by genre\n");
    printf("2. Search by type\n");
    printf("3. Search by release year\n");
    printf("4. Combination of all\n");
    printf("Choose a filter you'd like to set: ");

    int userInput;
    while (true) {
        int res = scanf("%d", &userInput);
        if (!clearBufferIntegers(res)) continue;
        if (userInput < 1 || userInput > 4) {
            printf("Input should be between 1 and 4! Try again.\n");
            continue;
        }
        break;
    }

    switch (userInput) {
        case 1:
            searchTitleByGenre(titlesData);
            break;
        case 2:
            searchTitleByType(titlesData);
            break;
        case 3:
            searchTitleByYear(titlesData);
            break;
        case 4:
            searchTitleByAll(titlesData);
            break;
        default:
            printf("An error occurred!");
            break;
    }
}
