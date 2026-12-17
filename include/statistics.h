#ifndef RATINGPLATFORMPROJECT_STATISTICS_H
#define RATINGPLATFORMPROJECT_STATISTICS_H

#include "rating.h"
#include "title.h"

// Stores a title's average score and rating count.
typedef struct titleRatingStatistic {
    title_t title;
    double averageRating;
    int ratingsCount;
} titleRatingStatistic_t;

// Stores the total number of titles, users, and ratings.
typedef struct platformTotals {
    int titlesCount;
    int usersCount;
    int ratingsCount;
} platformTotals_t;

// Calculates the number of ratings per title across the platform.
double calculateAverageRatingsPerTitle(const titlesData_t *titlesData, const ratingsData_t *ratingsData);

// Fills results with up to n titles ranked by average rating.
int getTopRatedTitles(const titlesData_t *titlesData, const ratingsData_t *ratingsData, int n,
                     titleRatingStatistic_t *results, int resultsCapacity);

// Fills results with the highest-rated title in each genre.
int getHighestRatedTitlePerGenre(const titlesData_t *titlesData, const ratingsData_t *ratingsData,
                                 titleRatingStatistic_t *results, int resultsCapacity);

// Returns the current counts of titles, users, and ratings.
platformTotals_t getPlatformTotals(const titlesData_t *titlesData, const usersData_t *usersData,
                                  const ratingsData_t *ratingsData);

#endif //RATINGPLATFORMPROJECT_STATISTICS_H
