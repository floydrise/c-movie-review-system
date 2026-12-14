//
// Created by pc on 12.12.2026 г..
//


#ifndef RATINGPLATFORMPROJECT_MENUS_H
#define RATINGPLATFORMPROJECT_MENUS_H

#include "title.h"
#include "user.h"

void displayMainMenu();
void displayTitlesMenu() ;
void displayRatingsMenu(const userData *usersData);
void displayStatisticsMenu() ;
void displayAdministrationMenu(user_t *u, userData *usersData, title_t *t, titlesData_t *titlesData);

#endif //RATINGPLATFORMPROJECT_MENUS_H
