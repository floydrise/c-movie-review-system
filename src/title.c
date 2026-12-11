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

bool insertTitle(title_t *t) {
    FILE *fptr = fopen("../db/titles.txt", "a");

    if (fptr == NULL) {
        fprintf(stderr, "Could not opern titles.txt");
        fclose(fptr);
        return false;
    }


    return true;
}
