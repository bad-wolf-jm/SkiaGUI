#include <clay.h>
#include <clay_api.h>
#include <render_skia.h>

#include "test_layout.h"

#include <cstdio>
#include <iostream>

#include <GLFW/glfw3.h>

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

#if defined( _WIN32 )
// #    include "font_find_windows.h"
// #    include "font_find_windows.cpp"
#    include "include/ports/SkTypeface_win.h"
#else
#    include "include/ports/SkFontMgr_fontconfig.h"
#    include "include/ports/SkFontScanner_FreeType.h"
#    include <unistd.h>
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

Clay_Vector2 g_scrollDelta = { 0.0f, 0.0f };
double       g_lastTime    = 0.0;
double       g_deltaTime   = 0.0;
void         scroll_callback( GLFWwindow *window, double xoffset, double yoffset )
{
    g_scrollDelta.x += xoffset;
    g_scrollDelta.y += yoffset;
}

int main()
{
    glfwInit();
    glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
    glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 2 );
    glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
    glfwWindowHint( GLFW_DEPTH_BITS, 0 );
    glfwWindowHint( GLFW_STENCIL_BITS, 0 );

    GLFWwindow *win = glfwCreateWindow( 1900, 1000, "Skia+GLFW", NULL, NULL );
    if( !win )
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwSetFramebufferSizeCallback( win, framebuffer_size_callback );
    glfwSetScrollCallback( win, scroll_callback );
    glfwMakeContextCurrent( win );
    glfwSwapInterval( 1 ); // vsync

    // Create GPU context from current GL context

    int width  = 0;
    int height = 0;
    glfwGetWindowSize( win, &width, &height );

    // Wrap default framebuffer
    fbInfo.fFBOID  = 0;
    fbInfo.fFormat = GL_RGBA8;
    grCtx          = GrDirectContexts::MakeGL( nullptr );
    target         = GrBackendRenderTargets::MakeGL( width, height, 1, 0, fbInfo );
    surface        = SkSurfaces::WrapBackendRenderTarget( grCtx.get(), target, kBottomLeft_GrSurfaceOrigin, kRGBA_8888_SkColorType,
                                                          SkColorSpace::MakeSRGB(), nullptr );

#if !defined( _WIN32 )
    SkFontStyle      fontstyle( 300, 5, SkFontStyle::kUpright_Slant );
    sk_sp<SkFontMgr> fm = SkFontMgr_New_FontConfig( nullptr, SkFontScanner_Make_FreeType() );
    typeface            = fm->matchFamilyStyle( "JetBrainsMono Nerd Font Mono", fontstyle );
#else
    std::wstring     font_name = L"Consolas";
    SkFontStyle      fontstyle( 300, 5, SkFontStyle::kUpright_Slant );
    sk_sp<SkFontMgr> fm = SkFontMgr_New_DirectWrite();
    typeface =
        fm->makeFromFile( "C:\\Users\\jalbert\\AppData\\Local\\Microsoft\\Windows\\Fonts\\JetBrainsMonoNLNerdFont-Medium.ttf", 0 );
    if( typeface == nullptr )
    {
        std::cout << "font not found" << std::endl;
        typeface = fm->matchFamilyStyle( "Consolas", fontstyle );
    }
#endif

    uint64_t   totalMemorySize = Clay_MinMemorySize();
    Clay_Arena arena           = Clay_CreateArenaWithCapacityAndMemory( totalMemorySize, malloc( totalMemorySize ) );
    Clay_Initialize( arena, Clay_Dimensions{ .width = (float)width, .height = (float)height }, Clay_ErrorHandler{ HandleClayErrors } );
    Clay_SetMeasureTextFunction( Console_MeasureText, (void *)&typeface );
    // Clay_SetDebugModeEnabled(true);

    while( !glfwWindowShouldClose( win ) )
    {
        glfwPollEvents();

        glfwGetWindowSize( win, &width, &height );
        double xpos, ypos;
        glfwGetCursorPos( win, &xpos, &ypos );
        bool isMouseDown = glfwGetMouseButton( win, GLFW_MOUSE_BUTTON_LEFT ) == GLFW_PRESS;

        Clay_Vector2 scrollDelta = g_scrollDelta;
        g_scrollDelta            = { 0.0f, 0.0f };

        double now  = glfwGetTime();
        g_deltaTime = ( now - g_lastTime ) * 1000.0;
        g_lastTime  = now;

        Clay_SetLayoutDimensions( Clay_Dimensions{ (float)width, (float)height } );
        Clay_SetPointerState( Clay_Vector2{ .x = (float)xpos, .y = (float)ypos }, isMouseDown );
        Clay_UpdateScrollContainers( true, scrollDelta, g_deltaTime );

        Clay_RenderCommandArray renderCommands = test_layout(g_deltaTime);

        SkCanvas *canvas = surface->getCanvas();
        canvas->clear( SK_ColorWHITE );
        Clay_Skia_Render( canvas, typeface, renderCommands, width, height );

        grCtx->flushAndSubmit();
        glfwSwapBuffers( win );
    }
    glfwDestroyWindow( win );
    glfwTerminate();
}
