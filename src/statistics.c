#include "../include/statistics.h"
#include "../include/user.h"

#include <string.h>

static int boundedCount(const int count, const int capacity) {
    if (count < 0) return 0;
    return count < capacity ? count : capacity;
}

static int collectRatedTitleStatistics(const titlesData_t *titlesData, const ratingsData_t *ratingsData,
                                       titleRatingStatistic_t results[TITLES_MAX_SIZE]) {
    if (titlesData == NULL || ratingsData == NULL) return 0;

    const int titlesCount = boundedCount(titlesData->titlesCount, TITLES_MAX_SIZE);
    const int ratingsCount = boundedCount(ratingsData->ratingsCount, RATINGS_MAX_SIZE);
    int resultCount = 0;

    for (int i = 0; i < titlesCount; ++i) {
        int titleRatingsCount = 0;
        int scoreTotal = 0;

        for (int j = 0; j < ratingsCount; ++j) {
            if (ratingsData->ratings[j].titleId == titlesData->titles[i].id) {
                ++titleRatingsCount;
                scoreTotal += ratingsData->ratings[j].score;
            }
        }

        if (titleRatingsCount == 0) continue;

        results[resultCount].title = titlesData->titles[i];
        results[resultCount].averageRating = (double) scoreTotal / titleRatingsCount;
        results[resultCount].ratingsCount = titleRatingsCount;
        ++resultCount;
    }

    return resultCount;
}

double calculateAverageRatingsPerTitle(const titlesData_t *titlesData, const ratingsData_t *ratingsData) {
    if (titlesData == NULL || ratingsData == NULL) return 0.0;

    const int titlesCount = boundedCount(titlesData->titlesCount, TITLES_MAX_SIZE);
    if (titlesCount == 0) return 0.0;

    const int ratingsCount = boundedCount(ratingsData->ratingsCount, RATINGS_MAX_SIZE);
    return (double) ratingsCount / titlesCount;
}

int getTopRatedTitles(const titlesData_t *titlesData, const ratingsData_t *ratingsData, const int n,
                     titleRatingStatistic_t *results, const int resultsCapacity) {
    if (n <= 0 || results == NULL || resultsCapacity <= 0) return 0;

    titleRatingStatistic_t titleStatistics[TITLES_MAX_SIZE];
    const int titleStatisticsCount = collectRatedTitleStatistics(titlesData, ratingsData, titleStatistics);
    const int limit = n < resultsCapacity ? n : resultsCapacity;
    int resultCount = 0;

    for (int i = 0; i < titleStatisticsCount; ++i) {
        int insertAt = resultCount;
        for (int j = 0; j < resultCount; ++j) {
            if (titleStatistics[i].averageRating > results[j].averageRating) {
                insertAt = j;
                break;
            }
        }

        if (insertAt >= limit) continue;

        const int lastIndex = resultCount < limit ? resultCount : limit - 1;
        for (int j = lastIndex; j > insertAt; --j) {
            results[j] = results[j - 1];
        }
        results[insertAt] = titleStatistics[i];
        if (resultCount < limit) ++resultCount;
    }

    return resultCount;
}

int getHighestRatedTitlePerGenre(const titlesData_t *titlesData, const ratingsData_t *ratingsData,
                                 titleRatingStatistic_t *results, const int resultsCapacity) {
    if (results == NULL || resultsCapacity <= 0) return 0;

    titleRatingStatistic_t titleStatistics[TITLES_MAX_SIZE];
    const int titleStatisticsCount = collectRatedTitleStatistics(titlesData, ratingsData, titleStatistics);
    int resultCount = 0;

    for (int i = 0; i < titleStatisticsCount; ++i) {
        int genreIndex = -1;
        for (int j = 0; j < resultCount; ++j) {
            if (strcmp(titleStatistics[i].title.genre, results[j].title.genre) == 0) {
                genreIndex = j;
                break;
            }
        }

        if (genreIndex == -1) {
            if (resultCount == resultsCapacity) continue;
            results[resultCount] = titleStatistics[i];
            ++resultCount;
        } else if (titleStatistics[i].averageRating > results[genreIndex].averageRating) {
            results[genreIndex] = titleStatistics[i];
        }
    }

    return resultCount;
}

platformTotals_t getPlatformTotals(const titlesData_t *titlesData, const usersData_t *usersData,
                                  const ratingsData_t *ratingsData) {
    return (platformTotals_t) {
        .titlesCount = titlesData == NULL ? 0 : boundedCount(titlesData->titlesCount, TITLES_MAX_SIZE),
        .usersCount = usersData == NULL ? 0 : boundedCount(usersData->usersCount, USERS_MAX_SIZE),
        .ratingsCount = ratingsData == NULL ? 0 : boundedCount(ratingsData->ratingsCount, RATINGS_MAX_SIZE)
    };
}
