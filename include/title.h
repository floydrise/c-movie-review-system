#ifndef RATING_PLATFORM_PROJECT_TITLE_H
#define RATING_PLATFORM_PROJECT_TITLE_H

#define TITLE_NAME_LEN 100
#define TITLE_GENRE_LEN 50
#define TITLE_DIRECTOR_LEN 100
#define TITLES_MAX_SIZE 100

typedef struct ratingsData ratingsData_t;
typedef struct usersData usersData_t;

typedef enum titleType : int { typeMovie = 1, typeSeries } titleType;


// Stores metadata for a movie or series.
typedef struct title {
    int id;
    char name[TITLE_NAME_LEN];
    titleType type;
    int releaseYear;
    char genre[TITLE_GENRE_LEN];
    char director[TITLE_DIRECTOR_LEN];
    int duration;
} title_t;

// Holds the platform's titles and their count.
typedef struct titlesData {
    title_t titles[TITLES_MAX_SIZE];
    int titlesCount;
} titlesData_t;


// Initialises a title with its identifying and descriptive details.
void createTitle(title_t *t, int id, const char *name, titleType type, int releaseYear,
                 const char *genre,
                 const char *director,
                 int duration);

// Prints a title's details.
void printTitle(const title_t *t);

// Prompts for a title and saves it to the database and in-memory collection.
bool insertTitle(title_t *t, titlesData_t *titlesData);

// Loads titles from the database into memory.
void getAllTitles(titlesData_t *titlesData);

// Removes a title from the database and in-memory collection by ID.
void deleteTitleById(titlesData_t *titlesData, int titleId);

// Prompts for and validates a title ID.
bool askForTitle(int *titleId, const titlesData_t *titlesData);

// Displays ratings and reviewer names for a selected title.
void listTitlesRatings(titlesData_t *titlesData, const ratingsData_t *ratingsData, usersData_t *userData);

// Prompts the user to select a title search filter.
void filterTitlesMenu(titlesData_t *titlesData);

// Searches titles by genre.
void searchTitleByGenre(const titlesData_t *titlesData);

// Searches titles by movie or series type.
void searchTitleByType(titlesData_t *titlesData);

// Searches titles by release year.
void searchTitleByYear(const titlesData_t *titlesData);

// Searches titles by genre, type, and release year.
void searchTitleByAll(const titlesData_t *titlesData);

#endif //RATING_PLATFORM_PROJECT_TITLE_H
