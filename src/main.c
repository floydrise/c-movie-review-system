#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../include/rating.h"
#include "../include/title.h"
#include "../include/user.h"
#include "../include/menus.h"

int main() {
    /*user_t users[USERS_MAX_SIZE];
    int userCount = 0;
    int nextUserId = 0;
    if (getAllUsers(users, &userCount)) {
        for (int i = 0; i < userCount; ++i) {
            printUser(&users[i]);
        }
        nextUserId = users[userCount - 1].id + 1;
        printf("Next available id: %d\n", nextUserId);
    }
    user_t u = {0};
    insertUser(&u, users, &userCount, &nextUserId);

    for (int i = 0; i < userCount; ++i) {
        printUser(&users[i]);
    }
    printf("Next available id: %d\n", nextUserId);*/

    title_t t = {0};
    title_t titles[TITLES_MAX_SIZE];
    int titlesCount = 0;
    if (insertTitle(&t, titles, &titlesCount)) {
        printf("All good!\n");
        for (int i = 0; i < titlesCount; ++i) {
            printTitle(&titles[i]);
        }
    } else {
        printf("Something went wrong!");
    };
}
