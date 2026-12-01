#include"window.h"
#include<algorithm>

Window::Window(size_t width, size_t height, HINSTANCE hInstance) : screenWidth(0), screenHeight(0), screenBuffer(nullptr) {
    // Create and register WindowClass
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

    if (m_hWnd == NULL)
    {
        // LATER: Throw exception and quit.
        isRunning = false;
    }

    // Allocate screen buffer
    RECT rect;
    GetClientRect(m_hWnd, &rect);
    AllocateScreenBuffer(rect.right - rect.left, rect.bottom - rect.top);

    ShowWindow(m_hWnd, SW_SHOW);

    Window::hInstance = hInstance;
    isRunning = true;
}
Window::~Window() {
    ReleaseScreenBuffer();
    DestroyWindow(m_hWnd);
}

void Window::AllocateScreenBuffer(int width, int height) {
    if (screenWidth == width && screenHeight == height && screenBuffer != nullptr) {
        return;
    }

    // Free old buffer
    if (screenBuffer != nullptr) {
        delete[] screenBuffer;
    }

    // Allocate new buffer
    screenWidth = width; screenHeight = height;
    screenBuffer = new uint32_t[width * height];

    // Set pixels to black
    std::fill(screenBuffer, screenBuffer + (width * height), 0 << 16 | 0 << 8 | 0);

    // Setup bitmap info
    frameBitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    frameBitmapInfo.bmiHeader.biWidth = width;
    frameBitmapInfo.bmiHeader.biHeight = height;
    frameBitmapInfo.bmiHeader.biPlanes = 1;
    frameBitmapInfo.bmiHeader.biBitCount = 32;
    frameBitmapInfo.bmiHeader.biCompression = BI_RGB;
}
void Window::ReleaseScreenBuffer() {
    screenWidth = 0; screenHeight = 0;
    if (screenBuffer != nullptr)
        delete[] screenBuffer;
}

void Window::PollEvents() {
    // Process window messages
    MSG msg = { };

    // Loop through messages
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT)
            break;

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void Window::UpdateWindow() {
}

void Window::UpdateScreenPixels(uint32_t* pixels) {
    // Update back buffer
    memcpy(screenBuffer, pixels, screenWidth * screenHeight * sizeof(uint32_t));

    // Send paint msg
    InvalidateRect(m_hWnd, nullptr, FALSE);
    ::UpdateWindow(m_hWnd);
}

LRESULT CALLBACK Window::WndMessageSetup(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_CREATE) {
        const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);

        // Retrieve Window's class instance points from CREATESTRUCT
        Window* wndPtr = static_cast<Window*>(pCreate->lpCreateParams);

        // Set Window's UserData long pointer to Window class instance
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(wndPtr));
        // Update window's procedure from WndMessageSetup to WndMessageThunk
        SetWindowLongPtr(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::WndMessageThunk));

        return wndPtr->WndHandleMessage(hwnd, uMsg, wParam, lParam);
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
LRESULT CALLBACK Window::WndMessageThunk(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    // Retrieve Window's class instance points from UserData Window's long pointer
    Window* wndPtr = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    // Call the window's class instance handle message function
    return wndPtr->WndHandleMessage(hwnd, uMsg, wParam, lParam);
}
LRESULT CALLBACK Window::WndHandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg)
    {
    case WM_PAINT: {
        PAINTSTRUCT paint = { 0 };
        HDC hdc = BeginPaint(hwnd, &paint);

        StretchDIBits(hdc,
            0, 0, screenWidth, screenHeight,
            0, 0, screenWidth, screenHeight,
            screenBuffer,
            &frameBitmapInfo, DIB_RGB_COLORS, SRCCOPY
        );

        ReleaseDC(hwnd, hdc);
        EndPaint(hwnd, &paint);
    } break;

    case WM_SIZE: {
        int newWidth = LOWORD(lParam);
        int newHeight = HIWORD(lParam);

        AllocateScreenBuffer(newWidth, newHeight);
    } break;

    case WM_CLOSE:
    case WM_QUIT: {
        isRunning = false;
    } break;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}