#include "renderer.hpp"

#include <windows.h>
#include <dwmapi.h>
#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <shell/menu.hpp>

#include <algorithm>
#include <string>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace {

namespace config = shell::config;

constexpr DWORD style = WS_OVERLAPPEDWINDOW;
constexpr float smallestWidth = 420;
constexpr float smallestHeight = 360;

std::wstring widen(const char* text) {
    const int count = MultiByteToWideChar(CP_UTF8, 0, text, -1, nullptr, 0);
    std::wstring wide(std::max(count, 1) - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text, -1, wide.data(), count);
    return wide;
}

COLORREF rgb(ImU32 color) {
    return RGB(color >> IM_COL32_R_SHIFT & 0xff, color >> IM_COL32_G_SHIFT & 0xff, color >> IM_COL32_B_SHIFT & 0xff);
}

SIZE outerSize(float clientWidth, float clientHeight, UINT dpi) {
    RECT bounds{0, 0, LONG(clientWidth + 0.5f), LONG(clientHeight + 0.5f)};
    AdjustWindowRectExForDpi(&bounds, style, FALSE, 0, dpi);
    return {bounds.right - bounds.left, bounds.bottom - bounds.top};
}

// title barin e vizaton windowsi, ketu merr vetem ngjyrat e menus
void matchTitleBar(HWND window) {
    constexpr DWORD darkMode = 20, borderColor = 34, captionColor = 35, textColor = 36;
    const ImVec4 header = ImGui::ColorConvertU32ToFloat4(config::color::header);
    const BOOL dark = 0.299f * header.x + 0.587f * header.y + 0.114f * header.z < 0.5f;
    const COLORREF border = rgb(config::color::line);
    const COLORREF caption = rgb(config::color::header);
    const COLORREF text = rgb(config::color::text);
    DwmSetWindowAttribute(window, darkMode, &dark, sizeof dark);
    DwmSetWindowAttribute(window, borderColor, &border, sizeof border);
    DwmSetWindowAttribute(window, captionColor, &caption, sizeof caption);
    DwmSetWindowAttribute(window, textColor, &text, sizeof text);
}

void resize(HWND window, SIZE size, bool centered) {
    MONITORINFO monitor{sizeof monitor};
    GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor);
    const RECT& area = monitor.rcWork;
    RECT current{};
    GetWindowRect(window, &current);
    const int w = std::min<int>(size.cx, area.right - area.left);
    const int h = std::min<int>(size.cy, area.bottom - area.top);
    const int x = centered ? (area.left + area.right - w) / 2 : std::clamp<int>(current.left, area.left, area.right - w);
    const int y = centered ? (area.top + area.bottom - h) / 2 : std::clamp<int>(current.top, area.top, area.bottom - h);
    SetWindowPos(window, nullptr, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

class Preview {
public:
    bool failed = false;

    explicit Preview(HWND window) : window(window), dpi(GetDpiForWindow(window)) {}

    ~Preview() {
        if (graphics)
            renderer.shutdownImGui();
        if (platform)
            ImGui_ImplWin32_Shutdown();
        if (ImGui::GetCurrentContext())
            ImGui::DestroyContext();
    }

    bool start() {
        resize(window, outerSize(config::windowWidth * scale(), config::windowHeight * scale(), dpi), true);
        if (!renderer.create(window))
            return false;
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::GetIO().IniFilename = nullptr;
        shell::setup(scale(), shell::LayoutMode::Window);
        platform = ImGui_ImplWin32_Init(window);
        graphics = platform && renderer.initImGui();
        return graphics;
    }

    void frame() {
        RECT client{};
        GetClientRect(window, &client);
        if (failed || !client.right || !client.bottom)
            return;
        if (!renderer.beginFrame(client.right, client.bottom)) {
            failed = true;
            return;
        }

        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        menu.draw();
        ImGui::Render();

        const HRESULT result = renderer.present();
        failed = FAILED(result);
        if (result == DXGI_STATUS_OCCLUDED)
            Sleep(50);
        apply();
    }

    void rescale(UINT monitorDpi) {
        dpi = monitorDpi;
        ImGui::GetIO().Fonts->Clear();
        shell::setup(scale(), shell::LayoutMode::Window);
        renderer.rebuildFonts();
    }

    SIZE smallest() const { return outerSize(smallestWidth * scale(), smallestHeight * scale(), dpi); }

private:
    HWND window;
    UINT dpi;
    desktop::Renderer renderer;
    shell::Menu menu;
    bool platform = false;
    bool graphics = false;
    int titled = -1;
    int alpha = 255;
    bool topmost = false;
    float zoom = menu.options.menuScale;

    float scale() const { return dpi / 96.f * zoom / 100; }

    // opsionet e Settings qe prekin vete dritaren
    void apply() {
        const auto& options = menu.options;
        if (titled != int(options.showGame)) {
            titled = options.showGame;
            auto title = widen(config::brand);
            if (options.showGame)
                title += L" - " + widen(config::game);
            SetWindowTextW(window, title.c_str());
        }
        if (const int value = int(options.opacity * 2.55f + 0.5f); value != alpha) {
            alpha = value;
            const auto extended = GetWindowLongPtrW(window, GWL_EXSTYLE);
            SetWindowLongPtrW(window, GWL_EXSTYLE, alpha < 255 ? extended | WS_EX_LAYERED : extended & ~WS_EX_LAYERED);
            if (alpha < 255)
                SetLayeredWindowAttributes(window, 0, BYTE(alpha), LWA_ALPHA);
        }
        if (topmost != options.alwaysOnTop) {
            topmost = options.alwaysOnTop;
            SetWindowPos(window, topmost ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        // pret sa te leshohet slideri, pastaj dritarja rritet bashke me menune
        if (zoom != options.menuScale && !ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            RECT client{};
            GetClientRect(window, &client);
            const float factor = options.menuScale / zoom;
            zoom = options.menuScale;
            rescale(dpi);
            if (!IsZoomed(window))
                resize(window, outerSize(client.right * factor, client.bottom * factor, dpi), false);
        }
    }
};

LRESULT CALLBACK handleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam))
        return 1;

    auto* preview = reinterpret_cast<Preview*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    switch (message) {
    case WM_SIZE:
        // pa kte menuja ngrin kur i ndryshon permasat dritares
        if (preview && wParam != SIZE_MINIMIZED)
            preview->frame();
        return 0;
    case WM_GETMINMAXINFO:
        if (preview) {
            const SIZE smallest = preview->smallest();
            reinterpret_cast<MINMAXINFO*>(lParam)->ptMinTrackSize = {smallest.cx, smallest.cy};
        }
        return 0;
    case WM_DPICHANGED: {
        if (preview)
            preview->rescale(HIWORD(wParam));
        const auto& bounds = *reinterpret_cast<const RECT*>(lParam);
        SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                     bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool run(HWND window, int show) {
    Preview preview(window);
    if (!preview.start())
        return false;
    SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&preview));
    ShowWindow(window, show);

    MSG message{};
    while (message.message != WM_QUIT && !preview.failed) {
        if (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        } else if (IsIconic(window)) {
            WaitMessage();
        } else {
            preview.frame();
        }
    }
    if (IsWindow(window))
        SetWindowLongPtrW(window, GWLP_USERDATA, 0);
    return !preview.failed;
}

}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    if (!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))
        SetProcessDPIAware();
    const auto title = widen(config::brand);
    WNDCLASSW wc{};
    wc.lpfnWndProc = handleMessage;
    wc.hInstance = instance;
    wc.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(rgb(config::color::panel));
    wc.lpszClassName = L"MenuShellPreview";
    if (!RegisterClassW(&wc))
        return 1;

    HWND window = CreateWindowW(wc.lpszClassName, title.c_str(), style, CW_USEDEFAULT, CW_USEDEFAULT,
                                CW_USEDEFAULT, CW_USEDEFAULT, nullptr, nullptr, instance, nullptr);
    if (window)
        matchTitleBar(window);
    const bool success = window && run(window, show);
    if (IsWindow(window))
        DestroyWindow(window);
    UnregisterClassW(wc.lpszClassName, instance);
    DeleteObject(wc.hbrBackground);
    if (!success)
        MessageBoxW(nullptr, L"Could not render the Direct3D 11 preview.", title.c_str(), MB_ICONERROR);
    return success ? 0 : 1;
}
