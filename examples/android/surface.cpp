#include "surface.hpp"

#include <EGL/eglext.h>
#include <android/log.h>

bool EglSurface::open(ANativeWindow* window) {
    close();
    if (initialize(window))
        return true;

    __android_log_print(ANDROID_LOG_ERROR, "MenuShell", "EGL setup failed (%#x)", eglGetError());
    close();
    return false;
}

bool EglSurface::initialize(ANativeWindow* window) {
    const EGLint attributes[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT_KHR,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8,
        EGL_NONE
    };
    const EGLint version[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    EGLint count = 0;
    EGLint format = 0;
    EGLConfig config = nullptr;
    display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY || !eglInitialize(display, nullptr, nullptr) ||
        !eglChooseConfig(display, attributes, &config, 1, &count) || count == 0 ||
        !eglGetConfigAttrib(display, config, EGL_NATIVE_VISUAL_ID, &format) ||
        ANativeWindow_setBuffersGeometry(window, 0, 0, format) != 0)
        return false;

    context = eglCreateContext(display, config, EGL_NO_CONTEXT, version);
    surface = eglCreateWindowSurface(display, config, window, nullptr);
    return context != EGL_NO_CONTEXT && surface != EGL_NO_SURFACE &&
           eglMakeCurrent(display, surface, surface, context);
}

void EglSurface::close() {
    if (display == EGL_NO_DISPLAY)
        return;

    eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    if (surface != EGL_NO_SURFACE)
        eglDestroySurface(display, surface);
    if (context != EGL_NO_CONTEXT)
        eglDestroyContext(display, context);
    eglTerminate(display);
    display = EGL_NO_DISPLAY;
    surface = EGL_NO_SURFACE;
    context = EGL_NO_CONTEXT;
}

EglSurface::Result EglSurface::present() const {
    if (eglSwapBuffers(display, surface))
        return Result::presented;
    return eglGetError() == EGL_CONTEXT_LOST ? Result::contextLost : Result::failed;
}
