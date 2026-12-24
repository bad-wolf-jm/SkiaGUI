
add_executable(test_2
    Source/main.cpp
    # Source/render_skia.cpp
    # Source/test_layout.cpp
    # Source/clay.cpp
    # Source/clay_debug.cpp
    # Source/clay_context.cpp
    # Source/font_find_windows.cpp
)

target_include_directories(test_2 PUBLIC ../../ThirdParty/skia/src)
target_link_directories(test_2 PUBLIC ../../ThirdParty/skia/out/Release)

set(LIBRARIES SkiaGui skia glfw)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    list(APPEND LIBRARIES opengl32 Dwrite)
else()
    list(APPEND LIBRARIES GL freetype fontconfig)
endif()

target_link_libraries(test_2 PUBLIC ${LIBRARIES}) 
#     SkiaGui 
#     # freetype
#     # fontconfig
#     # GL
#     opengl32
#     skia
#     glfw
#     Dwrite
# )
