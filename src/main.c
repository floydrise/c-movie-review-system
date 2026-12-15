#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../include/rating.h"
#include "../include/title.h"
#include "../include/user.h"
#include "../include/menus.h"


int main() {
    /*user_t u = {0};
    usersData_t usersData = {0};
    getAllUsers(&usersData);
    printAllUsers(&usersData);

    titlesData_t titlesData = {0};
    getAllTitles(&titlesData);
    for (int i = 0; i < titlesData.titlesCount; ++i) {
        printTitle(&titlesData.titles[i]);
    }*/

    /*title_t t = {0};

    printf("%s", users.users[0].email);

    displayRatingsMenu(&users);*/

    /*usersData_t users = {0};
     if (getAllUsers(&users)) {
         printAllUsers(&users);
     }
     deleteUser(&users, 2);
     printf("DELETED\n");
     printAllUsers(&users);

     user_t u = {0};

     insertUser(&u, &users);

     printf("New\n");

     printAllUsers(&users);
     */

    /*title_t t = {0};
    titlesData_t titlesData = {0};

    getAllTitles(&titlesData);
    printf("!!! ON LOAD !!!\n");
    for (int i = 0; i < titlesData.titlesCount; ++i) {
        printTitle(&titlesData.titles[i]);
    }

    insertTitle(&t, &titlesData);

    deleteTitleById(&titlesData, 1);
    printf("\n !!! AFTER DELETING !!! \n");
    for (int i = 0; i < titlesData.titlesCount; ++i) {
        printTitle(&titlesData.titles[i]);
    }*/

    /*title_t t = {0};
    titlesData_t titlesData = {0};

    usersData_t usersData = {0};
    if (getAllUsers(&usersData)) {
        printAllUsers(&usersData);
    }

    getAllTitles(&titlesData);
    int titleId;
    askForTitle(&titleId, &titlesData);
    printf("%d", titleId);
    int score = 0;
    askForScore(&score);
    printf("Score: %d", score);
    */

    // ? Test flow for inserting a rating
    titlesData_t titlesData = {0};
    getAllTitles(&titlesData);

    ratingsData_t ratingsData = {0};
    getAllRatings(&ratingsData);
    printf("Before inserting!\n");
    for (int i = 0; i < ratingsData.ratingsCount; ++i) {
        printRating(&ratingsData.ratings[i]);
    }

    rateTitleMenu(0, &titlesData, &ratingsData);

    printf("\nAfter inserting!\n");
    for (int i = 0; i < ratingsData.ratingsCount; ++i) {
        printRating(&ratingsData.ratings[i]);
    }
}
