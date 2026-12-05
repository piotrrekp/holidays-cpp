cmake_minimum_required(VERSION 3.21)
project(holidays-find-package-example LANGUAGES CXX)

find_package(holidays 0.1.0 REQUIRED)

add_executable(app main.cpp)
set_target_properties(app PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(app PRIVATE holidays::holidays)
