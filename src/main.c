#include "../include/menus.h"

int main() {
    titlesData_t titlesData = {0};
    usersData_t usersData = {0};
    ratingsData_t ratingsData = {0};

    getAllTitles(&titlesData);
    if (!getAllUsers(&usersData)) {
        return 1;
    }
    getAllRatings(&ratingsData);
    displayMainMenu(&usersData, &ratingsData, &titlesData);
    return 0;
}
