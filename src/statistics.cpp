//
// Created by pc on 17.12.2026 г..
//
#include "../include/statistics.h"
#include <stdio.h>

void totalNumber(usersData_t *usersData, titlesData_t *titlesData, ratingsData_t *ratingsData) {
    printf("Total users: %d, total titles: %d, total ratings: %d\n", usersData->usersCount, titlesData->titlesCount,
           ratingsData->ratingsCount);
}

void topTitles(titlesData_t *titlesData) {
    for (int i = 0; i < titlesData->titlesCount;i++) {
        printf("Title: %s, ratings total: %d, ratingsSum: %d\n", titlesData->titles[i].name,
               titlesData->titles[i].ratingsCount, titlesData->titles[i].sumRating);
    }
}
