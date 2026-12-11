#include "../include/title.h"
#include <stdio.h>
#include <string.h>

/*
 * This function can be used to create a new title
 */
void createTitle(title_t *t, const int id, const char *name, const titleType type, const int releaseYear,
                 const char *genre,
                 const char *director,
                 const int duration) {
    t->id = id;

    /*
     * Use strncpy to prevent buffer overflow and undefined behaviour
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

/*
 * Title coming from main, title count keeps track of titles in the array
 *
 */
bool insertTitle(title_t *t, int *titlesCount) {
    FILE *fptr = fopen("../db/titles.txt", "a");

    if (fptr == NULL) {
        fprintf(stderr, "Could not opern titles.txt");
        fclose(fptr);
        return false;
    }

    // assign ID
    // TODO: rework with array after testing
    t->id = *titlesCount;

    // ask for title name
    printf("Enter title name (prohibited character: '|'): ");
    //! use fgets() to prevent buffer overflow
    fgets(t->name, TITLE_NAME_LEN, fptr);
    //! remove trailing new line
    t->name[strcspn(t->name, "\n")] = 0;

    /*
     TODO:
        1. Handle type (movie/series)
        2. handle release year
        3. handle genre
        4. handle director
        5. handle duration (if movie - minutes, else if series - episodes)
     */

    //WORK ABOVE THIS LINE:  if all good, done things below
    (*titlesCount)++;
    fclose(fptr);
    return true;
}
