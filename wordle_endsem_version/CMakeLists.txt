cmake_minimum_required(VERSION 3.16)

project(WordleEndsem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(WordleEndsem
    main.cpp
    wordle.cpp
    wordle.h
    dynamicarray.h
    wordlewindow.cpp
    wordlewindow.h
)

target_link_libraries(WordleEndsem PRIVATE Qt6::Widgets)

# Place the dictionary beside the executable so it can be found at runtime.
configure_file(words.txt words.txt COPYONLY)
