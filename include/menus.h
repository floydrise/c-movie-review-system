#ifndef RATINGPLATFORMPROJECT_MENUS_H
#define RATINGPLATFORMPROJECT_MENUS_H

#include "title.h"
#include "user.h"

// Displays the main navigation menu.
void displayMainMenu();

// Displays the available title actions.
void displayTitlesMenu();

// Identifies a user and displays the rating actions.
void displayRatingsMenu(usersData_t *usersData, ratingsData_t *ratingsData, titlesData_t *titlesData);

// Displays the statistics menu.
void displayStatisticsMenu();

// Verifies administrator access and displays management actions.
void displayAdministrationMenu(user_t *u, usersData_t *usersData, title_t *t, titlesData_t *titlesData,
                               ratingsData_t *ratingsData);

#endif //RATINGPLATFORMPROJECT_MENUS_H
