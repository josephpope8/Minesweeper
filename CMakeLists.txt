
cmake_minimum_required(VERSION 3.30)
project(minesweeper)

set(CMAKE_CXX_STANDARD 20)

add_executable(minesweeper minesweeper.cpp minesweeper.h Button.h Button.cpp GameState.h GameState.cpp Tile.h Tile.cpp Toolbox.h Toolbox.cpp)

set(SFML_DIR "C:/Libraries/SFML-2.5.1/lib/cmake/SFML")
find_package(SFML 2.5 COMPONENTS graphics audio REQUIRED)

include_directories("C:/Libraries/SFML-2.5.1/include")

target_link_libraries(minesweeper sfml-graphics sfml-window sfml-system sfml-audio)

