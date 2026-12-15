#include "GLFW/glfw3.h"

#include "include/gpu/ganesh/SkSurfaceGanesh.h"
#include "include/gpu/ganesh/GrDirectContext.h"
#include "include/gpu/ganesh/GrBackendSurface.h"

#include "include/gpu/ganesh/gl/GrGLDirectContext.h"
#include "include/gpu/ganesh/gl/GrGLInterface.h"
#include "include/gpu/ganesh/gl/GrGLBackendSurface.h"

#include "include/core/SkCanvas.h"
#include "include/core/SkColorSpace.h"
#include "include/core/SkSurface.h"

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 0);
    glfwWindowHint(GLFW_STENCIL_BITS, 0);

    GLFWwindow* win = glfwCreateWindow(960, 640, "Skia+GLFW", NULL, NULL);
    if (!win) { glfwTerminate(); return EXIT_FAILURE; }
    glfwMakeContextCurrent(win);
    glfwSwapInterval(1); // vsync

    // Create GPU context from current GL context
    auto grCtx = GrDirectContexts::MakeGL(nullptr);

    // Wrap default framebuffer
    GrGLFramebufferInfo fbInfo;
    fbInfo.fFBOID = 0;
    fbInfo.fFormat = GL_RGBA8;
    GrBackendRenderTarget target = GrBackendRenderTargets::MakeGL(960, 640, 1, 0, fbInfo);

    sk_sp<SkSurface> surface = SkSurfaces::WrapBackendRenderTarget(
        grCtx.get(), target, kBottomLeft_GrSurfaceOrigin,
        kRGBA_8888_SkColorType, SkColorSpace::MakeSRGB(), nullptr);

    while (!glfwWindowShouldClose(win)) {
        glfwWaitEvents();
        SkCanvas* canvas = surface->getCanvas();
        canvas->clear(SK_ColorWHITE);

        SkPaint paint;
        paint.setColor(SK_ColorBLUE);
        canvas->drawRect({100, 200, 300, 500}, paint);

        grCtx->flushAndSubmit();
        glfwSwapBuffers(win);
    }
    glfwDestroyWindow(win);
    glfwTerminate();
}   
