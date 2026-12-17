#ifndef RATING_PLATFORM_PROJECT_TITLE_H
#define RATING_PLATFORM_PROJECT_TITLE_H

#define TITLE_NAME_LEN 100
#define TITLE_GENRE_LEN 50
#define TITLE_DIRECTOR_LEN 100
#define TITLES_MAX_SIZE 100

typedef struct ratingsData ratingsData_t;
typedef struct usersData usersData_t;

typedef enum titleType : int { typeMovie = 1, typeSeries } titleType;


/**
 * @brief Represents a movie or series in the rating platform.
 *
 * Stores the metadata associated with a title, including its
 * unique identifier, name, type, release year, genre, director,
 * and duration.
 */
typedef struct title {
    int id;
    char name[TITLE_NAME_LEN];
    titleType type;
    int releaseYear;
    char genre[TITLE_GENRE_LEN];
    char director[TITLE_DIRECTOR_LEN];
    int duration;
    int ratingsCount;
    int sumRating;
} title_t;

typedef struct titlesData {
    title_t titles[TITLES_MAX_SIZE];
    int titlesCount;
} titlesData_t;


/**
 * @brief Initialises a title structure with the provided values.
 *
 * Copies the supplied title information into an existing title_t structure.
 * String fields are copied with a maximum length to prevent buffer overflow
 * and are explicitly null-terminated.
 *
 * @param t Pointer to the title structure to initialise.
 * @param id Unique identifier assigned to the title.
 * @param name Title name.
 * @param type Title type (movie or series).
 * @param releaseYear Year the title was released.
 * @param genre Title genre.
 * @param director Name of the title's director.
 * @param duration Duration in minutes (movie) or number of episodes (series).
 */
void createTitle(title_t *t, int id, const char *name, titleType type, int releaseYear,
                 const char *genre,
                 const char *director,
                 int duration);

/**
 * @brief Prints the information of a title to stdout.
 *
 * Displays the title's ID, name, type, release year, genre,
 * director, and duration.
 *
 * @param t Pointer to the title structure to print.
 */
void printTitle(const title_t *t);

/**
 * @brief Collects title information from the user and inserts it into the database.
 *
 * Prompts the user for title details, assigns a unique ID based on the
 * currently loaded titles, appends the title information to titles.txt,
 * and adds the title to the in-memory titles array.
 *
 * @param t Pointer to the title structure to populate.
 * @param titlesData Titles and their current count.
 *
 * @return true if the title was successfully written and inserted;
 *         false if the database file could not be opened.
 */
bool insertTitle(title_t *t, titlesData_t *titlesData);

void getAllTitles(titlesData_t *titlesData);

void deleteTitleById(titlesData_t *titlesData, int titleId);

bool askForTitle(int *titleId, const titlesData_t *titlesData);

void listTitlesRatings(titlesData_t *titlesData, const ratingsData_t *ratingsData, usersData_t *userData);

void filterTitlesMenu(titlesData_t *titlesData);

void searchTitleByGenre(const titlesData_t *titlesData);

void searchTitleByType(titlesData_t *titlesData);

void searchTitleByYear(const titlesData_t *titlesData);

void searchTitleByAll(const titlesData_t *titlesData);

#endif //RATING_PLATFORM_PROJECT_TITLE_H
