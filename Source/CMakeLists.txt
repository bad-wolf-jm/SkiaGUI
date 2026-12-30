
add_library(SkiaGui STATIC
    clay/clay.cpp
    clay/clay_api.cpp
    clay/elements.cpp
    clay/render_skia.cpp
)

find_package(OpenGL REQUIRED)
set(LIBRARIES glfw  skia)
if (CMAKE_SYSTEM_NAME STREQUAL "Windows")
    list(APPEND LIBRARIES opengl32)
else()
    list(APPEND LIBRARIES GL)
endif()

target_link_libraries(SkiaGui PUBLIC ${LIBRARIES})
target_link_directories(SkiaGui PUBLIC ../ThirdParty/skia/out/${CMAKE_BUILD_TYPE})
target_include_directories(SkiaGui PUBLIC
    clay
   ../ThirdParty/skia/src
)
