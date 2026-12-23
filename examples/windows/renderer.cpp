#include "renderer.hpp"

#include <imgui.h>
#include <backends/imgui_impl_dx11.h>
#include <shell/config.hpp>

namespace desktop {

bool Renderer::create(HWND window) {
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

bool Renderer::initImGui() {
    return ImGui_ImplDX11_Init(device.Get(), context.Get());
}

void Renderer::rebuildFonts() {
    ImGui_ImplDX11_InvalidateDeviceObjects();
}

bool Renderer::resize(LONG w, LONG h) {
    context->OMSetRenderTargets(0, nullptr, nullptr);
    target.Reset();
    if (FAILED(swapChain->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0)))
        return false;

    width = w;
    height = h;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> buffer;
    return SUCCEEDED(swapChain->GetBuffer(0, IID_PPV_ARGS(&buffer)))
        && SUCCEEDED(device->CreateRenderTargetView(buffer.Get(), nullptr, &target));
}

bool Renderer::beginFrame(LONG w, LONG h) {
    if ((width != w || height != h) && !resize(w, h))
        return false;
    ImGui_ImplDX11_NewFrame();
    return true;
}

HRESULT Renderer::present() {
    const ImVec4 panel = ImGui::ColorConvertU32ToFloat4(shell::config::color::panel);
    const float background[] = {panel.x, panel.y, panel.z, 1.f};
    context->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
    context->ClearRenderTargetView(target.Get(), background);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    return swapChain->Present(1, 0);
}

void Renderer::shutdownImGui() {
    ImGui_ImplDX11_Shutdown();
}

}
