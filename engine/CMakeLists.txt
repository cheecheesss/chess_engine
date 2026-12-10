cmake_minimum_required(VERSION 3.15)
project(ChessEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Максимальная оптимизация скорости поиска
if(MSVC)
    add_compile_options(/O2)
else()
    add_compile_options(-O3 -march=native)
endif()

# Список всех .cpp файлов
add_executable(chess_engine
    src/main.cpp
    src/core/Position.cpp
    src/movegen/AttackDetection.cpp
    src/movegen/CastlingGenerator.cpp
    src/movegen/LegalMoveGenerator.cpp
    src/movegen/MoveApplication.cpp
    src/movegen/MoveGenerator.cpp
    src/movegen/PieceMoveGenerator.cpp
    src/search/Evaluator.cpp
    src/search/Negamax.cpp
    src/search/Search.cpp
)

# Подключаем папку с заголовками, чтобы работали инклуды вида #include <chess/core/Position.hpp>
target_include_directories(chess_engine PRIVATE include)
