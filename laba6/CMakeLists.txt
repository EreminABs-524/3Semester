cmake_minimum_required(VERSION 3.10)
project(lab6_postgres LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)

add_executable(lab6
    src/main.cpp
    src/Database.cpp
)
target_include_directories(lab6 PRIVATE include)
target_link_libraries(lab6 PRIVATE PostgreSQL::PostgreSQL)