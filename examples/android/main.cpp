#include <shell/menu.hpp>

#include <imgui.h>
#include <imgui_impl_android.h>
#include <imgui_impl_opengl3.h>

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include <android_native_app_glue.h>
#include <cfloat>
#include <pthread.h>

namespace {

class Preview {
public:
    explicit Preview(android_app& app) : app(app) {}
    ~Preview() { stop(); }

    bool active() const {
        return ready && app.activityState == APP_CMD_RESUME;
    }

    void start() {
        stop();
        if (!createSurface()) {
            __android_log_print(ANDROID_LOG_ERROR, "MenuShell", "EGL setup failed (%#x)", eglGetError());
            stop();
            ANativeActivity_finish(app.activity);
            return;
        }

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::GetIO().IniFilename = nullptr;
        const int dpi = AConfiguration_getDensity(app.config);
        const float scale = dpi > 0 && dpi < ACONFIGURATION_DENSITY_ANY ? dpi / 160.0f : 1.0f;
        shell::setup(scale);
        ImGui_ImplAndroid_Init(app.window);
        ImGui_ImplOpenGL3_Init("#version 300 es");
        ready = true;
    }

    void stop() {
        if (ready) {
            ImGui_ImplOpenGL3_Shutdown();
            ImGui_ImplAndroid_Shutdown();
            ImGui::DestroyContext();
            ready = false;
        }
        if (display != EGL_NO_DISPLAY) {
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
    }

    void draw() {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplAndroid_NewFrame();
        ImGui::NewFrame();

        const ImVec2 size = ImGui::GetIO().DisplaySize;
        pthread_mutex_lock(&app.mutex);
        const ARect bounds = app.contentRect;
        pthread_mutex_unlock(&app.mutex);
        if (bounds.left >= 0 && bounds.top >= 0 && bounds.right <= size.x && bounds.bottom <= size.y &&
            bounds.right > bounds.left && bounds.bottom > bounds.top) {
            menu.draw(ImVec2(bounds.left, bounds.top), ImVec2(size.x - bounds.right, size.y - bounds.bottom));
        } else {
            menu.draw();
        }

        ImGui::Render();
        glViewport(0, 0, static_cast<int>(size.x), static_cast<int>(size.y));
        glClearColor(16.f / 255, 17.f / 255, 19.f / 255, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        if (!eglSwapBuffers(display, surface)) {
            if (eglGetError() == EGL_CONTEXT_LOST)
                start();
            else
                stop();
        }
    }

private:
    bool createSurface() {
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
            ANativeWindow_setBuffersGeometry(app.window, 0, 0, format) != 0)
            return false;

        context = eglCreateContext(display, config, EGL_NO_CONTEXT, version);
        surface = eglCreateWindowSurface(display, config, app.window, nullptr);
        return context != EGL_NO_CONTEXT && surface != EGL_NO_SURFACE &&
               eglMakeCurrent(display, surface, surface, context);
    }

    android_app& app;
    shell::Menu menu;
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLContext context = EGL_NO_CONTEXT;
    EGLSurface surface = EGL_NO_SURFACE;
    bool ready = false;
};

void command(android_app* app, int32_t event) {
    auto& preview = *static_cast<Preview*>(app->userData);
    switch (event) {
    case APP_CMD_INIT_WINDOW:
        if (app->window)
            preview.start();
        break;
    case APP_CMD_TERM_WINDOW:
        preview.stop();
        break;
    case APP_CMD_GAINED_FOCUS:
    case APP_CMD_LOST_FOCUS:
        if (ImGui::GetCurrentContext())
            ImGui::GetIO().AddFocusEvent(event == APP_CMD_GAINED_FOCUS);
        break;
    }
}

int32_t input(android_app*, AInputEvent* event) {
    if (!ImGui::GetCurrentContext())
        return 0;
    if (AInputEvent_getType(event) == AINPUT_EVENT_TYPE_MOTION &&
        (AMotionEvent_getAction(event) & AMOTION_EVENT_ACTION_MASK) == AMOTION_EVENT_ACTION_CANCEL) {
        ImGuiIO& io = ImGui::GetIO();
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
        io.AddMouseButtonEvent(0, false);
        return 1;
    }
    return ImGui_ImplAndroid_HandleInputEvent(event);
}

}

void android_main(android_app* app) {
    Preview preview(*app);
    app->userData = &preview;
    app->onAppCmd = command;
    app->onInputEvent = input;

    while (!app->destroyRequested) {
        void* data = nullptr;
        const int result = ALooper_pollOnce(preview.active() ? 0 : -1, nullptr, nullptr, &data);
        if (result >= 0 && data) {
            auto* source = static_cast<android_poll_source*>(data);
            source->process(app, source);
        } else if (result == ALOOPER_POLL_ERROR) {
            return;
        } else if (preview.active()) {
            preview.draw();
        }
    }
}
