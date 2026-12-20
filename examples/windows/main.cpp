#include "renderer.hpp"

#include <windows.h>
#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <shell/menu.hpp>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace {

constexpr wchar_t title[] = L"Menu Preview";

LRESULT CALLBACK handleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam))
        return 1;

    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool run(HWND window, desktop::Renderer& renderer) {
    shell::Menu menu;
    for (;;) {
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT)
                return true;
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        RECT client{};
        GetClientRect(window, &client);
        if (IsIconic(window) || !client.right || !client.bottom) {
            WaitMessage();
            continue;
        }
        if (!renderer.beginFrame(client.right, client.bottom))
            return false;

        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        menu.draw();
        ImGui::Render();

        const HRESULT result = renderer.present();
        if (FAILED(result))
            return false;
        if (result == DXGI_STATUS_OCCLUDED)
            Sleep(50);
    }
}

bool preview(HWND window, UINT dpi, int show) {
    desktop::Renderer renderer;
    if (!renderer.create(window))
        return false;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    shell::setup(dpi / 96.f, shell::LayoutMode::Desktop);
    const bool platform = ImGui_ImplWin32_Init(window);
    const bool graphics = platform && renderer.initImGui();
    bool success = false;
    if (graphics) {
        ShowWindow(window, show);
        success = run(window, renderer);
        renderer.shutdownImGui();
    }
    if (platform)
        ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    return success;
}

}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    SetProcessDPIAware();
    const UINT dpi = GetDpiForSystem();
    WNDCLASSW wc{};
    wc.lpfnWndProc = handleMessage;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"MenuShellPreview";
    if (!RegisterClassW(&wc))
        return 1;

    RECT bounds{0, 0, MulDiv(900, dpi, 96), MulDiv(600, dpi, 96)};
    AdjustWindowRect(&bounds, WS_OVERLAPPEDWINDOW, FALSE);
    HWND window = CreateWindowW(wc.lpszClassName, title, WS_OVERLAPPEDWINDOW,
                                CW_USEDEFAULT, CW_USEDEFAULT,
                                bounds.right - bounds.left, bounds.bottom - bounds.top,
                                nullptr, nullptr, instance, nullptr);
    const bool success = window && preview(window, dpi, show);
    if (IsWindow(window))
        DestroyWindow(window);
    UnregisterClassW(wc.lpszClassName, instance);
    if (!success)
        MessageBoxW(nullptr, L"Could not render the Direct3D 11 preview.", title, MB_ICONERROR);
    return success ? 0 : 1;
}
