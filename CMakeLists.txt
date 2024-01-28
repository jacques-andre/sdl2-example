cmake_minimum_required(VERSION 3.15)
project(example)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(include)

add_executable(${PROJECT_NAME} src/main.cpp include/app.h src/app.cpp)
target_link_libraries(${PROJECT_NAME} ${SDL2_LIBRARIES} ${SDL2_ttf_LIBRARIES})
