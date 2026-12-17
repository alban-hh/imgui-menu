#pragma once

#include <EGL/egl.h>
#include <android/native_window.h>

class EglSurface {
public:
    enum class Result { presented, contextLost, failed };

    EglSurface() = default;
    ~EglSurface() { close(); }
    EglSurface(const EglSurface&) = delete;
    EglSurface& operator=(const EglSurface&) = delete;

    bool open(ANativeWindow* window);
    void close();
    Result present() const;

private:
    bool initialize(ANativeWindow* window);

    EGLDisplay display = EGL_NO_DISPLAY;
    EGLContext context = EGL_NO_CONTEXT;
    EGLSurface surface = EGL_NO_SURFACE;
};
