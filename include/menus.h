//
// Created by pc on 12.12.2026 г..
//


#ifndef RATINGPLATFORMPROJECT_MENUS_H
#define RATINGPLATFORMPROJECT_MENUS_H

#include "title.h"
#include "user.h"

void displayMainMenu();
void displayTitlesMenu() ;
void displayRatingsMenu(user_t users[USERS_MAX_SIZE],const int *userCount);
void displayStatisticsMenu() ;
void displayAdministrationMenu(user_t *u,user_t users[USERS_MAX_SIZE], int *userCount,title_t *t,title_t titles[TITLES_MAX_SIZE],int *titlesCount);

#endif //RATINGPLATFORMPROJECT_MENUS_H
