#include "../include/title.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../include/utils.h"

/*
 * This function can be used to create a new title
 */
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

/*
 * This function can be used to print a title
 * Accepts a pointer
 */
void printTitle(const title_t *t) {
    printf("\n*** TITLE ***\n");
    printf("ID: %d\n", t->id);
    printf("Name: %s\n", t->name);
    printf("Type: %s\n", t->type == typeMovie ? "Movie" : "Series");
    printf("Release year: %d\n", t->releaseYear);
    printf("Genre: %s\n", t->genre);
    printf("Director: %s\n", t->director);
    printf("Duration: %d %s\n", t->duration, t->type == typeMovie ? "minutes" : "episodes");
}

void takeTitleTypeInput(int *inTitleType) {
    //menus need to be in a loop
    printf("Select title type\n");
    printf("1. Movie\n");
    printf("2. Series\n");
    printf("Choice: ");
   int result= scanf("%d", inTitleType);
    clearBuffer(result);
}

/*
 * Title coming from main, title count keeps track of titles in the array
 *
 */
bool insertTitle(title_t *t, int *titlesCount) {
    // open file
    FILE *fptr = fopen("../db/titles.txt", "a");

    // assert file opened properly
    if (fptr == NULL) {
        fprintf(stderr, "Could not open titles.txt");
        fclose(fptr);
        return false;
    }

    // handle ID
    // TODO: rework with array after testing
    t->id = *titlesCount;

    // handle title name
    {
        printf("Enter title name (prohibited character: '|'): ");
        //! use fgets() to prevent buffer overflow
        fgets(t->name, TITLE_NAME_LEN, stdin);
        //! remove trailing new line - https://www.geeksforgeeks.org/c/strcspn-in-c/
        t->name[strcspn(t->name, "\n")] = 0;
    }

    // handle type (movie/series)
    {
        int inTitleType = 0;
        takeTitleTypeInput(&inTitleType);
        while (inTitleType != 1 && inTitleType != 2) {
            printf("\nInvalid input!\n");
            takeTitleTypeInput(&inTitleType);
        }
        t->type = inTitleType == 1 ? typeMovie : typeSeries;
    }

    //handle release year
    {
        // get current year - https://www.w3schools.com/c/c_date_time.php
        time_t now = time(nullptr);
        const struct tm *localNow = localtime(&now);
        int inReleaseyear = 0;
        const int currentYear = localNow->tm_year + 1900;
        while (true) {
            printf("Enter release year (1900 - %d): ", currentYear);
            int result =scanf("%d", &inReleaseyear);
            clearBuffer(result);
            if (inReleaseyear < 1900 || inReleaseyear > currentYear) {
                printf("Invalid input!\n");
            } else {
                break;
            }
        }

        t->releaseYear = inReleaseyear;
    }

    //handle genre
    {
        printf("Enter genre: ");
        fgets(t->genre, TITLE_GENRE_LEN, stdin);
        //! remove trailling new char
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
        printf("Enter duration (number): ");
       int result= scanf("%d", &t->duration);
        clearBuffer(result);
    }

    fprintf(fptr, "%d|%s|%s|%d|%s|%s|%d",
            t->id,
            t->name,
            t->type == typeMovie ? "movie" : "series",
            t->releaseYear,
            t->genre,
            t->director, t->duration);
    //WORK ABOVE THIS LINE:  if all good, do things below
    (*titlesCount)++;
    fclose(fptr);
    return true;
}
