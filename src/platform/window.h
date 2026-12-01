#pragma once

#define NOMINMAX

#include<stdint.h>
#include<Windows.h>

class Window {
public:
	Window(size_t width, size_t height, HINSTANCE hInstance);
	~Window();

	HINSTANCE GetHInstance() const { return hInstance; }
	HWND GetHWND() const { return m_hWnd; }
	bool IsRunning() const { return isRunning; }

	size_t GetScreenWidth() const { return screenWidth; }
	size_t GetScreenHeight() const { return screenHeight; }

	void PollEvents();
	void UpdateWindow();

	void UpdateScreenPixels(uint32_t* pixels);

private:
	HWND m_hWnd;
	HINSTANCE hInstance;

	bool isRunning;

	BITMAPINFO frameBitmapInfo = { 0 };
	
	size_t screenWidth, screenHeight;
	uint32_t* screenBuffer;

private:
	static LRESULT CALLBACK WndMessageSetup(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static LRESULT CALLBACK WndMessageThunk(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT CALLBACK WndHandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	void AllocateScreenBuffer(int width, int height);
	void ReleaseScreenBuffer();
};