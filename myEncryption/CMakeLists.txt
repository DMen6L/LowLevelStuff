cmake_minimum_required(VERSION 3.20)

project(LowLevelStuff LANGUAGES C)

add_executable(app
    main.c
    symmetric/encrypt.c
)
