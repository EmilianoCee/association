cmake_minimum_required(VERSION 3.16)
project(association_firmware CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -fno-exceptions -fno-rtti)

# Folder in ports/ to build. "host" runs on your computer.
set(PORT "host" CACHE STRING "Port to build")

add_library(app STATIC app/player.cpp)
target_include_directories(app PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(player ports/${PORT}/main.cpp)
target_link_libraries(player PRIVATE app)

if(PORT STREQUAL "host")
    enable_testing()
    add_executable(test_player tests/test_player.cpp)
    target_link_libraries(test_player PRIVATE app)
    add_test(NAME player COMMAND test_player)
endif()
