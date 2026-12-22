cmake_minimum_required(VERSION 3.14)
project(contacts_db VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PostgreSQL REQUIRED)
find_package(OpenSSL REQUIRED)

include(FetchContent)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG        v5.0.0
)
set(FTXUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(FTXUI_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(FTXUI_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(FTXUI_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(ftxui)

set(SOURCES
    src/main.cpp
    src/Database.cpp
    src/Crypto.cpp
    src/Auth.cpp
    src/Audit.cpp
    src/Utils.cpp
)

set(HEADERS
    include/Database.h
    include/Crypto.h
    include/Auth.h
    include/Audit.h
    include/Utils.h
)

add_executable(contacts_db ${SOURCES} ${HEADERS})

target_include_directories(contacts_db PRIVATE
    ${PostgreSQL_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(contacts_db PRIVATE
    ftxui::component
    ftxui::dom
    ftxui::screen
    pqxx
    ${PostgreSQL_LIBRARIES}
    OpenSSL::SSL
    OpenSSL::Crypto
)

if(WIN32)
    target_link_libraries(contacts_db PRIVATE ws2_32 crypt32)
endif()

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/exportAudit)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/exportCities)

add_custom_command(TARGET contacts_db POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/sql
        ${CMAKE_BINARY_DIR}/sql
    COMMENT "Копирование sql/init.sql в build/sql/"
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(contacts_db PRIVATE -O2)
endif()

target_compile_options(contacts_db PRIVATE -Wall -Wextra)

install(TARGETS contacts_db DESTINATION bin)
install(DIRECTORY include/ DESTINATION include/contacts_db)
install(DIRECTORY sql/ DESTINATION share/contacts_db/sql)