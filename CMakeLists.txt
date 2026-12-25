cmake_minimum_required(VERSION 4.0)
project(doubly_linked_list_ C)

set(CMAKE_C_STANDARD 11)

add_executable(doubly_linked_list_ main.c
        double_list.h
        double_list.c)
