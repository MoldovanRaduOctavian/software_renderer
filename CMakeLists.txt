cmake_minimum_required(VERSION 3.16)

set(CMAKE_C_COMPILER "clang")
set(CMAKE_CXX_COMPILER "clang++")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# set the project name and version
project(SoftwareRenderer VERSION 1.0)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_subdirectory(libs/SDL EXCLUDE_FROM_ALL)
add_subdirectory(libs/SDL_image EXCLUDE_FROM_ALL)
add_subdirectory(libs/SDL_mixer EXCLUDE_FROM_ALL)
add_subdirectory(libs/SDL_ttf EXCLUDE_FROM_ALL)

file(GLOB_RECURSE src_files src/*.cpp src/*.h)

add_executable(SoftwareRenderer main.cpp ${src_files})

target_include_directories(SoftwareRenderer PUBLIC ${src_files})

# Link the SDL3 library
target_link_libraries(SoftwareRenderer PRIVATE 
    SDL3_ttf::SDL3_ttf
    SDL3_mixer::SDL3_mixer
    SDL3_image::SDL3_image
    SDL3::SDL3
)


