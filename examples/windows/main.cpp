#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>

#include <imgui.h>
#include <backends/imgui_impl_dx11.h>
#include <backends/imgui_impl_win32.h>
#include <shell/menu.hpp>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace {

using Microsoft::WRL::ComPtr;

constexpr wchar_t title[] = L"Menu Preview";
constexpr float background[] = {16.f / 255.f, 17.f / 255.f, 19.f / 255.f, 1.f};

struct Renderer {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain> swapChain;
    ComPtr<ID3D11RenderTargetView> target;
    LONG width = 0;
    LONG height = 0;

    bool create(HWND window) {
        DXGI_SWAP_CHAIN_DESC desc{};
        desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.OutputWindow = window;
        desc.Windowed = TRUE;
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

        auto initialize = [&](D3D_DRIVER_TYPE driver) {
            return D3D11CreateDeviceAndSwapChain(
                nullptr, driver, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION,
                &desc, &swapChain, &device, nullptr, &context);
        };
        return SUCCEEDED(initialize(D3D_DRIVER_TYPE_HARDWARE))
            || SUCCEEDED(initialize(D3D_DRIVER_TYPE_WARP));
    }

    bool resize(LONG w, LONG h) {
        if (width == w && height == h)
            return true;

        context->OMSetRenderTargets(0, nullptr, nullptr);
        target.Reset();
        if (FAILED(swapChain->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0)))
            return false;

        width = w;
        height = h;
        ComPtr<ID3D11Texture2D> buffer;
        return SUCCEEDED(swapChain->GetBuffer(0, IID_PPV_ARGS(&buffer)))
            && SUCCEEDED(device->CreateRenderTargetView(buffer.Get(), nullptr, &target));
    }

    HRESULT present() {
        context->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
        context->ClearRenderTargetView(target.Get(), background);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        return swapChain->Present(1, 0);
    }
};

LRESULT CALLBACK handleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam))
        return 1;

    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool run(HWND window, Renderer& renderer) {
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
        if (!renderer.resize(client.right, client.bottom))
            return false;

        ImGui_ImplDX11_NewFrame();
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
    Renderer renderer;
    if (!renderer.create(window))
        return false;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    shell::setup(dpi / 96.f);
    const bool platform = ImGui_ImplWin32_Init(window);
    const bool graphics = platform && ImGui_ImplDX11_Init(renderer.device.Get(), renderer.context.Get());
    bool success = false;
    if (graphics) {
        ShowWindow(window, show);
        success = run(window, renderer);
        ImGui_ImplDX11_Shutdown();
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
