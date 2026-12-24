
add_executable(test_3
    Source/test_layout.cpp
    Source/main.cpp
    # Source/render_skia.cpp
    # Source/test_layout.cpp
    # Source/clay.cpp
    # Source/clay_debug.cpp
    # Source/clay_context.cpp
    # Source/font_find_windows.cpp
)

target_include_directories(test_3 PUBLIC ../../ThirdParty/skia/src)
target_link_directories(test_3 PUBLIC ../../ThirdParty/skia/out/Release)

set(LIBRARIES SkiaGui)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    list(APPEND LIBRARIES opengl32 Dwrite)
else()
    list(APPEND LIBRARIES GL freetype fontconfig)
endif()

target_link_libraries(test_3 PUBLIC ${LIBRARIES}) 
#     SkiaGui 
#     # freetype
#     # fontconfig
#     # GL
#     opengl32
#     skia
#     glfw
#     Dwrite
# )
