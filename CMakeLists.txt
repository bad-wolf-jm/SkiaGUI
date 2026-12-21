cmake_minimum_required(VERSION 3.6)

project(SkiaGui)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# find_package(glfw3 CONFIG REQUIRED)
# find_package(unofficial-skia CONFIG REQUIRED)

add_subdirectory(ThirdParty)
add_subdirectory(Source)
add_subdirectory(Programs)

