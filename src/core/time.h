#pragma once

#include<chrono>

class Time {
public:
	Time() = default;
	~Time() = default;

	void Start();
	void Update();

	float GetTimeElasped() const;
	float GetDeltaTime() const;

private:
	std::chrono::time_point<std::chrono::steady_clock> startTime;
	std::chrono::time_point<std::chrono::steady_clock> lastUpdateTime;
	std::chrono::time_point<std::chrono::steady_clock> currentTime;
};