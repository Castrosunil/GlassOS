#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <wrl/client.h>
#include <array>
#include <fstream>
#include <string>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "shcore.lib")

using Microsoft::WRL::ComPtr;

namespace {
constexpr wchar_t kClassName[] = L"GlassOS.DesktopSurface";
constexpr wchar_t kWindowTitle[] = L"Glass OS";
constexpr UINT kQuitHotkey = 0x47534F; // internal identifier

struct GlassParams {
    float targetSize[2];
    float surfaceCenter[2];
    float surfaceSize[2];
    float tint[4];
    float refraction;
    float edgeThickness;
    float blurRadius;
    float cornerRadius;
    float edgeLight;
    float opacity;
    float pointerOffset[2];
};

class GlassShell {
public:
    bool Initialize(HINSTANCE instance) {
        instance_ = instance;
        SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE);

        WNDCLASSEXW wc{sizeof(wc)};
        wc.hInstance = instance_;
        wc.lpfnWndProc = WindowProc;
        wc.lpszClassName = kClassName;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = nullptr;
        wc.style = CS_HREDRAW | CS_VREDRAW;
        if (!RegisterClassExW(&wc)) return false;

        desktop_ = GetDesktopWindow();
        hwnd_ = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
            kClassName, kWindowTitle, WS_POPUP,
            0, 0, 1, 1, desktop_, nullptr, instance_, this);
        if (!hwnd_) return false;

        SetWindowLongPtrW(hwnd_, GWL_EXSTYLE,
            GetWindowLongPtrW(hwnd_, GWL_EXSTYLE) | WS_EX_NOREDIRECTIONBITMAP);
        DwmSetWindowAttribute(hwnd_, DWMWA_TRANSITIONS_FORCEDISABLED, &trueValue_, sizeof(trueValue_));

        if (!CreateDevice()) return false;
        ResizeToDesktop();
        ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
        UpdateWindow(hwnd_);
        RegisterHotKey(hwnd_, kQuitHotkey, MOD_CONTROL | MOD_ALT | MOD_SHIFT, 'G');
        return true;
    }

    int Run() {
        MSG message{};
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        return static_cast<int>(message.wParam);
    }

private:
    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
        GlassShell* self = reinterpret_cast<GlassShell*>(GetWindowLongPtrW(window, GWLP_USERDATA));
        if (message == WM_NCCREATE) {
            auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<GlassShell*>(create->lpCreateParams);
            SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        }
        if (self) return self->HandleMessage(message, wParam, lParam);
        return DefWindowProcW(window, message, wParam, lParam);
    }

    LRESULT HandleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
        switch (message) {
        case WM_HOTKEY:
            if (wParam == kQuitHotkey) PostQuitMessage(0);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            ResizeToDesktop();
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_NCHITTEST:
            return HTTRANSPARENT; // decorative phase: do not block normal Windows interaction
        case WM_DESTROY:
            UnregisterHotKey(hwnd_, kQuitHotkey);
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(hwnd_, message, wParam, lParam);
        }
    }

    bool CreateDevice() {
        UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#ifdef _DEBUG
        flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif
        D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
        D3D_FEATURE_LEVEL chosen{};
        HRESULT result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
            levels, static_cast<UINT>(std::size(levels)), D3D11_SDK_VERSION,
            device_.GetAddressOf(), &chosen, context_.GetAddressOf());
        return SUCCEEDED(result);
    }

    void ResizeToDesktop() {
        RECT bounds{};
        GetWindowRect(GetDesktopWindow(), &bounds);
        SetWindowPos(hwnd_, HWND_TOPMOST, bounds.left, bounds.top,
            bounds.right - bounds.left, bounds.bottom - bounds.top,
            SWP_NOACTIVATE | SWP_SHOWWINDOW);
        InvalidateRect(hwnd_, nullptr, FALSE);
    }

    HINSTANCE instance_{};
    HWND desktop_{};
    HWND hwnd_{};
    ComPtr<ID3D11Device> device_;
    ComPtr<ID3D11DeviceContext> context_;
    BOOL trueValue_ = TRUE;
};
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    GlassShell shell;
    if (!shell.Initialize(instance)) {
        MessageBoxW(nullptr, L"Glass OS could not initialize its Windows graphics shell.",
            L"Glass OS", MB_ICONERROR | MB_OK);
        return 1;
    }
    return shell.Run();
}
