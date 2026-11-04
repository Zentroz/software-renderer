#include"window.h"

Window::Window(size_t width, size_t height, HINSTANCE hInstance) : frame(0, 0, nullptr) {
    // Registering window
    const wchar_t CLASS_NAME[] = L"Renderer Window Class";

    WNDCLASSW wc = { };
    wc.lpfnWndProc = WndMessageSetup;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClassW(&wc);

    // Creating window
    m_hWnd = CreateWindowEx(
        0,
        CLASS_NAME,
        // Window text
        L"Renderer",
        // Window style
        WS_OVERLAPPEDWINDOW,

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, width, height,

        NULL,  
        NULL,
        hInstance,
        this
    );

    RECT rect;
    GetClientRect(m_hWnd, &rect);
    AllocateFrame(rect.right - rect.left, rect.bottom - rect.top);

    if (m_hWnd == NULL)
    {
        // Throw exception and quit.
        isRunning = false;
    }

    Window::hInstance = hInstance;

    ShowWindow(m_hWnd, SW_SHOW);

    isRunning = true;
}
Window::~Window() {
    DestroyWindow(m_hWnd);
}

void Window::AllocateFrame(int width, int height) {
    if (frame.width == width && frame.height == height && frame.pixels != nullptr) {
        return;
    }

    // Free old buffer
    if (frame.pixels != nullptr) {
        delete[] frame.pixels;
    }

    // Allocate new buffer
    frame = Frame(width, height, new uint8_t[width * height * 4]);

    // Set pixels to black
    auto pixels = reinterpret_cast<uint32_t*>(frame.pixels);
    for (size_t y = 0; y < frame.height; y++)
    {
        for (size_t x = 0; x < frame.width; x++)
        {
            pixels[y * frame.width + x] = 0 << 16 | 0 << 8 | 0;
        }
    }

    // Setup bitmap info
    frameBitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    frameBitmapInfo.bmiHeader.biWidth = width;
    frameBitmapInfo.bmiHeader.biHeight = height;
    frameBitmapInfo.bmiHeader.biPlanes = 1;
    frameBitmapInfo.bmiHeader.biBitCount = 32;
    frameBitmapInfo.bmiHeader.biCompression = BI_RGB;
}

void Window::PollEvents() {
    // Process window messages
    MSG msg = { };

    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT)
            break;

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void Window::UpdateWindow() {
    // Send paint msg
    InvalidateRect(m_hWnd, nullptr, FALSE);
    ::UpdateWindow(m_hWnd);
}


LRESULT CALLBACK Window::WndMessageSetup(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_CREATE) {
        const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);

        Window* wndPtr = static_cast<Window*>(pCreate->lpCreateParams);

        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(wndPtr));
        SetWindowLongPtr(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::WndMessageThunk));

        return wndPtr->WndHandleMessage(hwnd, uMsg, wParam, lParam);
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
LRESULT CALLBACK Window::WndMessageThunk(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    Window* wndPtr = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    return wndPtr->WndHandleMessage(hwnd, uMsg, wParam, lParam);
}
LRESULT CALLBACK Window::WndHandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg)
    {
    case WM_PAINT: {
        PAINTSTRUCT paint = { 0 };
        HDC hdc = BeginPaint(hwnd, &paint);

        StretchDIBits(hdc,
            0, 0, frame.width, frame.height,
            0, 0, frame.width, frame.height,
            frame.pixels,
            &frameBitmapInfo, DIB_RGB_COLORS, SRCCOPY
        );

        ReleaseDC(hwnd, hdc);
        EndPaint(hwnd, &paint);
    } break;

    case WM_SIZE: {
        int newWidth = LOWORD(lParam);
        int newHeight = HIWORD(lParam);

        AllocateFrame(newWidth, newHeight);
    } break;

    case WM_CLOSE:
    case WM_QUIT: {
        isRunning = false;
    } break;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}