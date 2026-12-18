
add_library(SkiaGui STATIC
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_demo.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_opengl3.cpp
    imgui/backends/imgui_impl_glfw.cpp
)

find_package(OpenGL REQUIRED)
target_link_libraries(SkiaGui PUBLIC glfw opengl32)
target_include_directories(SkiaGui PUBLIC 
    imgui 
    imgui/backends
)
