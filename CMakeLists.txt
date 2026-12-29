cmake_minimum_required(VERSION 3.16)
project(ChessEngine LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(chess_core STATIC
    src/board.cpp
    src/movegen.cpp
    src/move.cpp
    src/zobrist.cpp
    src/game.cpp
    src/perft.cpp
    src/evaluation.cpp
    src/search.cpp
)
target_include_directories(chess_core PUBLIC include)
add_executable(chess_engine src/main.cpp)
target_link_libraries(chess_engine PRIVATE chess_core)
include(CTest)
if(BUILD_TESTING)
    add_executable(chess_regression tests/regression.cpp)
    target_link_libraries(chess_regression PRIVATE chess_core)
    add_test(NAME chess_regression COMMAND chess_regression)
endif()
