cmake_minimum_required(VERSION 3.16)
project(nba-guesser)

set(CMAKE_CXX_STANDARD 17)

find_package(CURL REQUIRED)

include_directories(include third_party)

add_executable(nba-guesser
    src/main.cpp
    src/api.cpp
    src/player.cpp
    src/game.cpp
)

target_link_libraries(nba-guesser CURL::libcurl)
