#include "clay.h"
#include "clay_types.h"
#include "layout.h"
#include "render_skia.h"

#include "clay.cpp"
#include "clay_debug.cpp"
#include "layout.cpp"
#include "render_skia.cpp"

#include <cstdio>
#include <iostream>
#include <unistd.h>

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
#include "include/ports/SkFontMgr_fontconfig.h"
#include "include/ports/SkFontScanner_FreeType.h"
// #include <windows.h>

// #include <consoleapi.h>

// const Clay_Color COLOR_LIGHT = (Clay_Color){224, 215, 210, 255};
// const Clay_Color COLOR_RED = (Clay_Color){168, 66, 28, 255};
// const Clay_Color COLOR_ORANGE = (Clay_Color){225, 138, 50, 255};

void HandleClayErrors( Clay_ErrorData errorData )
{
    printf( "%s", errorData.errorText.chars );
}

// int main()
// {
//
//     /// HANDLE hOut   = GetStdHandle( STD_OUTPUT_HANDLE );
//     /// DWORD  dwMode = 0; // Set to 1 for ANSI mode
//     /// if( GetConsoleMode( hOut, &dwMode ) )
//     /// {
//     ///     SetConsoleMode( hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING );
//     /// }
//
//     const int width       = 145;
//     const int height      = 41;
//     int       columnWidth = 16;
//
//     uint64_t   totalMemorySize = Clay_MinMemorySize();
//     Clay_Arena arena           = Clay_CreateArenaWithCapacityAndMemory( totalMemorySize, malloc( totalMemorySize ) );
//     Clay_Initialize( arena, Clay_Dimensions{ .width = (float)width * columnWidth, .height = (float)height * columnWidth },
//                      Clay_ErrorHandler{ HandleClayErrors } );
//     // Tell clay how to measure text
//     Clay_SetMeasureTextFunction( Console_MeasureText, &columnWidth );
//     ClayVideoDemo_Data demoData = ClayVideoDemo_Initialize();
//
//     while( true )
//     {
//         Clay_RenderCommandArray renderCommands = ClayVideoDemo_CreateLayout( &demoData );
//
//         Clay_Terminal_Render( renderCommands, width, height, columnWidth );
//
//         fflush( stdout );
//         sleep( 1 );
//     }
// }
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
    // Draw();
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
    SkFontStyle      fontstyle( 300, 5, SkFontStyle::kUpright_Slant );
    sk_sp<SkFontMgr> fm = SkFontMgr_New_FontConfig( nullptr, SkFontScanner_Make_FreeType() );
    typeface            = fm->matchFamilyStyle( "JetBrainsMono Nerd Font Mono", fontstyle );
    if( typeface == nullptr )
        std::cout << "font not found" << std::endl;
    SkFont font( typeface, 20 );

    int        columnWidth     = 16;
    uint64_t   totalMemorySize = Clay_MinMemorySize();
    Clay_Arena arena           = Clay_CreateArenaWithCapacityAndMemory( totalMemorySize, malloc( totalMemorySize ) );
    Clay_Initialize( arena, Clay_Dimensions{ .width = (float)width, .height = (float)height }, Clay_ErrorHandler{ HandleClayErrors } );
    // Tell clay how to measure text
    Clay_SetMeasureTextFunction( Console_MeasureText, &columnWidth );
    ClayVideoDemo_Data demoData = ClayVideoDemo_Initialize();

    while( !glfwWindowShouldClose( win ) )
    {
        glfwWaitEvents();

        glfwGetWindowSize( win, &width, &height );
        double xpos, ypos;
        glfwGetCursorPos( win, &xpos, &ypos );
        bool isMouseDown = false;
        Clay_SetLayoutDimensions( Clay_Dimensions{ (float)width, (float)height } );
        Clay_SetPointerState( Clay_Vector2{ .x = (float)xpos, .y = (float)ypos }, isMouseDown );

        Clay_RenderCommandArray renderCommands = ClayVideoDemo_CreateLayout( &demoData );

        SkCanvas *canvas = surface->getCanvas();
        canvas->clear( SK_ColorWHITE );
        Clay_Skia_Render( canvas, font, renderCommands, width, height );

        grCtx->flushAndSubmit();
        glfwSwapBuffers( win );
    }
    glfwDestroyWindow( win );
    glfwTerminate();
}
