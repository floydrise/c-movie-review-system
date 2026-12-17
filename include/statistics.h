//
// Created by pc on 17.12.2026 г..
//


#ifndef RATINGPLATFORMPROJECT_STATISTICS_H
#define RATINGPLATFORMPROJECT_STATISTICS_H
#include "../include/utils.h"

#include "../include/rating.h"
#include "../include/title.h"
#include "../include/user.h"

#ifdef __cplusplus
extern "C" {
#endif

void totalNumber(usersData_t *usersData,titlesData_t *titlesData, ratingsData_t *ratingsData);
void topTitles(titlesData_t *titlesData);

#ifdef __cplusplus
}
#endif

#endif //RATINGPLATFORMPROJECT_STATISTICS_H
