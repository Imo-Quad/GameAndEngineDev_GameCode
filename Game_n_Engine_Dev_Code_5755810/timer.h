#pragma once
#define _USE_MATH_DEFINES
#include <cmath>
#include <Windows.h>


class Timer {
public:
	LARGE_INTEGER freq; //num ticks per second
	LARGE_INTEGER start; //start time 

	Timer() {
		QueryPerformanceFrequency(&freq);
		reset();
	}

	//restart the 'start' time
	void reset() {
		QueryPerformanceCounter(&start);
	}

	//how much time has passed since last reset
	float dt() {
		LARGE_INTEGER current;
		QueryPerformanceCounter(&current); //fetches current preformance counter 
		float value = static_cast<float>(current.QuadPart - start.QuadPart) / freq.QuadPart;
		//ie. how many ticks have happened - how many ticks per second - work out how many seconds 
		reset();
		return value;
	}
};