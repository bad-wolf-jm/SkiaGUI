cmake_minimum_required(VERSION 3.6)

cmake_policy(SET CMP0091 NEW)

project(SkiaGui)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# find_package(glfw3 CONFIG REQUIRED)
# find_package(unofficial-skia CONFIG REQUIRED)

if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>" CACHE INTERNAL "")
    message(STATUS ${CMAKE_MSVC_RUNTIME_LIBRARY})
endif ()

add_subdirectory(ThirdParty)
add_subdirectory(Source)
add_subdirectory(Programs)

