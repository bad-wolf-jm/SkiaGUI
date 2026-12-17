

add_executable(test_2
    Source/main.cpp
    # Source/render_terminal.cpp
    # Source/layout.cpp
    # Source/clay.cpp
    # Source/clay_debug.cpp
)

target_include_directories(test_2 PUBLIC ../../ThirdParty/skia/src)
target_link_directories(test_2 PUBLIC ../../ThirdParty/skia/out/Release)
target_link_libraries(test_2 PUBLIC 
    SkiaGui 
    freetype
    fontconfig
    GL
    skia
    glfw
)
