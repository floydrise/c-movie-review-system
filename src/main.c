#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../include/rating.h"
#include "../include/title.h"
#include "../include/user.h"
#include "../include/menus.h"


int main() {
    displayMainMenu();
    // user_t users[USERS_MAX_SIZE];
    // int userCount = 0;
    // if(getAllUsers(users, &userCount)) {
    //     for (int i = 0; i < userCount; ++i) {
    //         printUser(&users[i]);
    //     }
    //     printf("Next available id: %d\n", userCount);
    // }
    //
    // user_t u = {0};
    //
    // insertUser(&u, users, &userCount);
    //
    // for(int i = 0;i<userCount;++i){
    //     printUser(&users[i]);
    // }
    // printf("Next available id: %d\n", userCount);

    return 0;
}

int main() {
    /*user_t users[USERS_MAX_SIZE];
    int userCount = 0;
    if (getAllUsers(users, &userCount)) {
        for (int i = 0; i < userCount; ++i) {
            printUser(&users[i]);
        }
        printf("Next available id: %d\n", userCount);
    }
    user_t u = {0};
    insertUser(&u, users, &userCount);

    for (int i = 0; i < userCount; ++i) {
        printUser(&users[i]);
    }
    printf("Next available id: %d\n", userCount);*/

    title_t t = {0};
    int titlesCount = 0;
    insertTitle(&t, &titlesCount);

