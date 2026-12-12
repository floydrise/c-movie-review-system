#include <stdio.h>
#include <time.h>

#include "../include/rating.h"
#include "../include/title.h"
#include "../include/user.h"

void display_main_menu() {
    printf("\n*** Main Menu ***\n");
    printf("1. Titles\n");
    printf("2. Reviews\n");
    printf("3. Statistics\n");
    printf("4. Management\n");
    printf("5. Exit\n");
}

void display_titles_menu() {
    printf("\n*** Titles ***\n");
    printf("1. List all titles\n");
    printf("2. Search for titles\n");
    printf("3. List reviews of a title\n");
    printf("4. Back\n");
}

void display_ratings_menu() {
    // TODO: [email identification] the program asks for the user's email address
    printf("\n*** Ratings ***\n");
    printf("1. Enter evaluation\n");
    printf("2. Delete my review\n");
    printf("3. Back\n");
}

void display_statistics_menu() {
    printf("\n*** Statistics Menu ***\n");
    // TODO: Everything
}

void display_administration_menu() {
    // TODO: ask for password
    printf("\n*** Administration ***\n");
    printf("1. Insert title\n");
    printf("2. Delete title\n");
    printf("3. Insert user\n");
    printf("4. List users\n");
    printf("5. Delete user\n");
    printf("6. Back\n");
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

    return 0;
}
