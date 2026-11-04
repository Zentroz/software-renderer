#pragma once

class Renderer {
public:
	Renderer() = default;
	~Renderer() = default;

	void SetScreenSize(size_t width, size_t height) { this->width = width; this->height = height; }

private:
	size_t width, height;
};