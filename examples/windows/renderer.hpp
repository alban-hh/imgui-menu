#pragma once

#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>

namespace desktop {

class Renderer {
public:
    bool create(HWND window);
    bool initImGui();
    void rebuildFonts();
    bool beginFrame(LONG w, LONG h);
    HRESULT present();
    void shutdownImGui();

private:
    Microsoft::WRL::ComPtr<ID3D11Device> device;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
    Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> target;
    LONG width = 0;
    LONG height = 0;

    bool resize(LONG w, LONG h);
};

}
