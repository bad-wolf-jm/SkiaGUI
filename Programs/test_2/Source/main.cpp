#include "clay.h"
#include "clay_types.h"
#include "render_skia.h"
#include "test_layout.h"

// #include "clay.cpp"
// #include "clay_debug.cpp"
// #include "clay_context.cpp"
// #include "render_skia.cpp"
// #include "test_layout.cpp"

#include <cstdio>
#include <iostream>
// #include <unistd.h>

#include "GLFW/glfw3.h"

#include "include/gpu/ganesh/GrBackendSurface.h"
#include "include/gpu/ganesh/GrDirectContext.h"
#include "include/gpu/ganesh/SkSurfaceGanesh.h"

#include "include/gpu/ganesh/gl/GrGLBackendSurface.h"
#include "include/gpu/ganesh/gl/GrGLDirectContext.h"
#include "include/gpu/ganesh/gl/GrGLInterface.h"

#include "include/core/SkCanvas.h"
#include "include/core/SkColorSpace.h"
#include "include/core/SkFont.h"
#include "include/core/SkFontMgr.h"
#include "include/core/SkFontScanner.h"
#include "include/core/SkFontStyle.h"
#include "include/core/SkSurface.h"
#include "include/core/SkTypeface.h"

// #include "include/ports/SkFontMgr_fontconfig.h"

#if defined( _WIN32 )
#    include "font_find_windows.h"
#endif

void HandleClayErrors( Clay_ErrorData errorData )
{
    printf( "%s", errorData.errorText.chars );
}

GrGLFramebufferInfo    fbInfo;
sk_sp<GrDirectContext> grCtx;
GrBackendRenderTarget  target;
sk_sp<SkSurface>       surface;
sk_sp<SkTypeface>      typeface;

void framebuffer_size_callback( GLFWwindow *win, int w, int h )
{
    target           = GrBackendRenderTargets::MakeGL( w, h, 1, 0, fbInfo );
    surface          = SkSurfaces::WrapBackendRenderTarget( grCtx.get(), target, kBottomLeft_GrSurfaceOrigin, kRGBA_8888_SkColorType,
                                                            SkColorSpace::MakeSRGB(), nullptr );
    SkCanvas *canvas = surface->getCanvas();
    glfwSwapBuffers( win );
}

int main()
{
    glfwInit();
    glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
    glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 2 );
    glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
    glfwWindowHint( GLFW_DEPTH_BITS, 0 );
    glfwWindowHint( GLFW_STENCIL_BITS, 0 );

    GLFWwindow *win = glfwCreateWindow( 960, 640, "Skia+GLFW", NULL, NULL );
    if( !win )
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwSetFramebufferSizeCallback( win, framebuffer_size_callback );
    glfwMakeContextCurrent( win );
    glfwSwapInterval( 1 ); // vsync

    // Create GPU context from current GL context
    grCtx = GrDirectContexts::MakeGL( nullptr );

    int width  = 0;
    int height = 0;
    glfwGetWindowSize( win, &width, &height );

    // Wrap default framebuffer
    fbInfo.fFBOID  = 0;
    fbInfo.fFormat = GL_RGBA8;
    target         = GrBackendRenderTargets::MakeGL( width, height, 1, 0, fbInfo );
    surface        = SkSurfaces::WrapBackendRenderTarget( grCtx.get(), target, kBottomLeft_GrSurfaceOrigin, kRGBA_8888_SkColorType,
                                                          SkColorSpace::MakeSRGB(), nullptr );

#if !defined( _WIN32 )
    SkFontStyle      fontstyle( 300, 5, SkFontStyle::kUpright_Slant );
    sk_sp<SkFontMgr> fm = SkFontMgr_New_FontConfig( nullptr, SkFontScanner_Make_FreeType() );
    typeface            = fm->matchFamilyStyle( "JetBrainsMono Nerd Font Mono", fontstyle );
    if( typeface == nullptr )
        std::cout << "font not found" << std::endl;
#else
    std::wstring font_name = L"JetBrainsMonoNL Nerd Font";

    auto font_normal      = get_font_paths( font_name, false, false ).front();
    auto font_bold        = get_font_paths( font_name, true, false ).front();
    auto font_italic      = get_font_paths( font_name, false, true ).front();
    auto font_bold_italic = get_font_paths( font_name, true, true ).front();

    sk_sp<SkFontMgr> fm = SkFontMgr::RefEmpty();
    // typeface            = fm->( "JetBrainsMono Nerd Font Mono", fontstyle );
    typeface = fm->makeFromFile( font_normal.c_str() );
    if( typeface == nullptr )
        std::cout << "font not found" << std::endl;
#endif

    int        columnWidth     = 16;
    uint64_t   totalMemorySize = Clay_MinMemorySize();
    Clay_Arena arena           = Clay_CreateArenaWithCapacityAndMemory( totalMemorySize, malloc( totalMemorySize ) );
    Clay_Initialize( arena, Clay_Dimensions{ .width = (float)width, .height = (float)height }, Clay_ErrorHandler{ HandleClayErrors } );

    // Tell clay how to measure text
    Clay_SetMeasureTextFunction( Console_MeasureText, &columnWidth );
    // ClayVideoDemo_Data demoData = ClayVideoDemo_Initialize();

    while( !glfwWindowShouldClose( win ) )
    {
        glfwWaitEvents();

        glfwGetWindowSize( win, &width, &height );
        double xpos, ypos;
        glfwGetCursorPos( win, &xpos, &ypos );
        bool isMouseDown = false;
        Clay_SetLayoutDimensions( Clay_Dimensions{ (float)width, (float)height } );
        Clay_SetPointerState( Clay_Vector2{ .x = (float)xpos, .y = (float)ypos }, isMouseDown );

        Clay_RenderCommandArray renderCommands = test_layout();

        SkCanvas *canvas = surface->getCanvas();
        canvas->clear( SK_ColorWHITE );
        Clay_Skia_Render( canvas, typeface, renderCommands, width, height );

        grCtx->flushAndSubmit();
        glfwSwapBuffers( win );
    }
    glfwDestroyWindow( win );
    glfwTerminate();
}
