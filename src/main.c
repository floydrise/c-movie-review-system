#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../include/rating.h"
#include "../include/title.h"
#include "../include/user.h"
#include "../include/menus.h"


int main() {
    user_t u = {0};
    user_t users[USERS_MAX_SIZE];
    int userCount = 0;
    getAllUsers(users,&userCount);

    title_t t = {0};
    title_t titles[TITLES_MAX_SIZE];
    int titlesCount = 0;
    getAllTitles(titles,&titlesCount);
printf("%s",users[0].email);

displayRatingsMenu(users, &userCount);

   // user_t users[USERS_MAX_SIZE];
   //  int userCount = 0;
   //  if (getAllUsers(users, &userCount)) {
   //      printAllUsers(users, userCount);
   //  }
   //  deleteUser(users, 2, &userCount);
   //  printf("DELETED\n");
   //  printAllUsers(users, userCount);
   //
   //  user_t u = {0};
   //
   //  insertUser(&u, users, &userCount);
   //
   //  printf("New\n");
   //
   //  printAllUsers(users, userCount);
   //
   //  title_t t = {0};
   //  title_t titles[TITLES_MAX_SIZE];
   //  int titlesCount = 0;
   //
   //  getAllTitles(titles, &titlesCount);
   //  printf("!!! ON LOAD !!!\n");
   //  for (int i = 0; i < titlesCount; ++i) {
   //      printTitle(&titles[i]);
   //  }
   //
   //  // insertTitle(&t, titles, &titlesCount);
   //
   //  deleteTitleById(titles, 1, &titlesCount);
   //  printf("\n !!! AFTER DELETING !!! \n");
   //  for (int i = 0; i < titlesCount; ++i) {
   //      printTitle(&titles[i]);
   //  }




}
