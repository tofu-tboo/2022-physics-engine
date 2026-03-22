#pragma once
class Timer
{
private:
	__int64 periodFrequency;
	double lastTime;
	double timeScale;
	double curTime;
	double deltaTime;

public:
	Timer();
	~Timer();
	void Update();

	double DeltaTime() const;
};

