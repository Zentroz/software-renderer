#include"time.h"

void Time::Start() {
	auto current = std::chrono::steady_clock::now();

	lastUpdateTime = current;
	currentTime = current;
}
void Time::Update() {
	lastUpdateTime = currentTime;
	currentTime = std::chrono::steady_clock::now();
}

float Time::GetTimeElasped() const {
	return std::chrono::duration<float>(currentTime - startTime).count();
}
float Time::GetDeltaTime() const {
	return std::chrono::duration<float>(currentTime - lastUpdateTime).count();
}