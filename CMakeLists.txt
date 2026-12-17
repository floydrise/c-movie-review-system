cmake_minimum_required(VERSION 4.3.1)
project(ratingPlatformProject LANGUAGES C CXX)

set(CMAKE_C_STANDARD 23)

add_executable(ratingPlatformProject src/main.c
        include/title.h
        src/title.c
        src/user.c
        include/user.h
        src/rating.c
        include/rating.h
        src/utils.c
        include/utils.h
        include/menus.h
        src/menus.c
        src/statistics.cpp
        include/statistics.h
)
