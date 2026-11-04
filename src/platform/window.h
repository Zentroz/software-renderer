#pragma once

#define NOMINMAX

#include<Windows.h>
#include<core/image.h>

class Window {
public:
	Window(size_t width, size_t height, HINSTANCE hInstance);
	~Window();

	HINSTANCE GetHInstance() const { return hInstance; }
	HWND GetHWND() const { return m_hWnd; }
	bool IsRunning() const { return isRunning; }

	Frame GetFrame() { return Frame(frame.width, frame.height, frame.pixels); }

	void PollEvents();
	void UpdateWindow();

private:
	HWND m_hWnd;
	HINSTANCE hInstance;

	bool isRunning;

	BITMAPINFO frameBitmapInfo = { 0 };
	Frame frame;

private:
	static LRESULT CALLBACK WndMessageSetup(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static LRESULT CALLBACK WndMessageThunk(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT CALLBACK WndHandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	void AllocateFrame(int width, int height);
};