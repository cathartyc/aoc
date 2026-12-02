cmake_minimum_required(VERSION 3.23)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_COMPILER /usr/bin/clang++)
set(CMAKE_CXX_STANDARD 23)

project(day01)

add_executable(main)
target_sources(main
PRIVATE
	main.cpp
)
target_compile_options(main
PRIVATE
    -Wall
    -Wextra
    -Werror
)
