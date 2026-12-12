#ifndef RATING_PLATFORM_PROJECT_TITLE_H
#define RATING_PLATFORM_PROJECT_TITLE_H

#define TITLE_NAME_LEN 100
#define TITLE_GENRE_LEN 50
#define TITLE_DIRECTOR_LEN 100
#define TITLES_MAX_SIZE 100


typedef enum titleType : int { typeMovie = 1, typeSeries } titleType;

typedef struct title {
    int id;
    char name[TITLE_NAME_LEN];
    titleType type;
    int releaseYear;
    char genre[TITLE_GENRE_LEN];
    char director[TITLE_DIRECTOR_LEN];
    int duration;
} title_t;

void createTitle(title_t *t, int id, const char *name, titleType type, int releaseYear,
                 const char *genre,
                 const char *director,
                 int duration);

void printTitle(const title_t *t);

bool insertTitle(title_t *t, title_t titles[TITLES_MAX_SIZE], int *titlesCount);

#endif //RATING_PLATFORM_PROJECT_TITLE_H
