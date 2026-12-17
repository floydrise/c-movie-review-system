//
// Created by pc on 12.12.2026 г..
//


#ifndef RATINGPLATFORMPROJECT_MENUS_H
#define RATINGPLATFORMPROJECT_MENUS_H

#include "title.h"
#include "user.h"

void displayMainMenu();

void displayTitlesMenu();

void displayRatingsMenu(usersData_t *usersData,ratingsData_t *ratingsData,titlesData_t *titlesData);

void displayStatisticsMenu();

void displayAdministrationMenu(user_t *u, usersData_t *usersData, title_t *t, titlesData_t *titlesData, ratingsData_t *ratingsData);

#endif //RATINGPLATFORMPROJECT_MENUS_H
