cmake_minimum_required(VERSION 3.21)

project(Project)

set(CMAKE_CXX_STANDARD 20)

find_package(SFML 2.5 COMPONENTS graphics audio REQUIRED)

add_executable(Project main.cpp GameMenu.cpp Classes/Object.cpp Factory/ObjectFactories.cpp Level.cpp Classes/Game.cpp Classes/Screens.cpp)

target_link_libraries(Project sfml-graphics sfml-audio)