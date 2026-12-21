cmake_minimum_required(VERSION 3.10)
project(lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# Общая библиотека примитивов синхронизации
add_library(sync_lib STATIC
    src/sync_primitives.cpp
)
target_include_directories(sync_lib PUBLIC include)
target_link_libraries(sync_lib PUBLIC Threads::Threads)

# Общий запуск через аргументы/меню
add_executable(lab4
    src/main.cpp
    src/part1.cpp
    src/part2.cpp
    src/part3.cpp
)
target_include_directories(lab4 PRIVATE include)
target_link_libraries(lab4 PRIVATE sync_lib)

# Отдельный запуск части 1
add_executable(lab4_part1
    src/main.cpp
    src/part1.cpp
)
target_compile_definitions(lab4_part1 PRIVATE RUN_PART_ONLY=1)
target_include_directories(lab4_part1 PRIVATE include)
target_link_libraries(lab4_part1 PRIVATE sync_lib)

# Отдельный запуск части 2
add_executable(lab4_part2
    src/main.cpp
    src/part2.cpp
)
target_compile_definitions(lab4_part2 PRIVATE RUN_PART_ONLY=2)
target_include_directories(lab4_part2 PRIVATE include)
target_link_libraries(lab4_part2 PRIVATE sync_lib)

# Отдельный запуск части 3
add_executable(lab4_part3
    src/main.cpp
    src/part3.cpp
)
target_compile_definitions(lab4_part3 PRIVATE RUN_PART_ONLY=3)
target_include_directories(lab4_part3 PRIVATE include)
target_link_libraries(lab4_part3 PRIVATE sync_lib)