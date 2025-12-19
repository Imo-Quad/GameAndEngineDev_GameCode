#pragma once
#define NOMINMAX
#include <Windows.h>
#include <string>
#define WINDOW_GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define WINDOW_GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))

class Window {
public:
	HWND hwnd;
	HINSTANCE hinstance;

	int height;
	int width;
	int window_x;
	int window_y;

	bool keys[256];
	int mousex;
	int mousey;
	bool mouseButtons[3];

	//mouse movement 
	int lastMouseX = 0;
	int lastMouseY = 0;
	int mouseDeltaX = 0;
	int mouseDeltaY = 0;
	bool firstMouse = true;

	//bool ignoreNextMouseMove = false;

	Window() {}

	void Init(float width, float height, std::string name);

	void updateMouse(int x, int y) {
		mousex = x;
		mousey = y;
		if (firstMouse) {
			lastMouseX = x;
			lastMouseY = y;
			firstMouse = false;
		}
		mouseDeltaX = x - lastMouseX;
		mouseDeltaY = y - lastMouseY;
		lastMouseX = x;
		lastMouseY = y;
	}

	/*void updateMouse(int x, int y) {
		if (ignoreNextMouseMove) {
			ignoreNextMouseMove = false;
			lastMouseX = x;
			lastMouseY = y;
			mouseDeltaX = 0;
			mouseDeltaY = 0;
			return;
		}
		mousex = x;
		mousey = y;
		if (firstMouse) {
			lastMouseX = x;
			lastMouseY = y;
			firstMouse = false;
		}
		mouseDeltaX = x - lastMouseX;
		mouseDeltaY = y - lastMouseY;
		lastMouseX = x;
		lastMouseY = y;
	}*/

	void processMessages();
};