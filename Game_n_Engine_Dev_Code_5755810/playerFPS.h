#pragma once

#include "animationManager.h"
#include "Math.h"

enum class gunState {
	Idle, Walk
};

class FPSCamera {
public:
	//pos and orientation
	Vec3 pos;
	float LtoR; //Left to Right
	float UtoD; //Up to Down

	//speed and sensitivity 
	float speed = 6.0f;
	float sensitivity = 0.1f;

	//vectors to store movement 
	Vec3 forward;
	Vec3 right;
	Vec3 up;

	Matrix view;

	animatedModel gun;
	AnimationInstance gunAnimation;
	animationManager<gunState> gun_manager;

	Vec3 gunOffset = Vec3(0.25f, -0.25f, 0.6f);
	float gunRot = 0.0f;

	//create a camera with a starting position and rotations for 'left to right' and 'up to down'
	FPSCamera(Vec3 startingPos = Vec3(29.7, 4.5, 30.0), float startingRotLR = -90.0f, float startingRotUD = 0.0f) : pos(startingPos), LtoR(startingRotLR), UtoD(startingRotUD) {
		updateVectors();
		updateView();
		ShowCursor(FALSE); //hide cursor
	}

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM) {
		gun.init(core, psos, shaders, texM, "Resources/Models/Uzi.gem");
		gunAnimation.init(&gun.mesh.animation, 0);
		gun_manager.init(&gunAnimation, &gun, gunState::Idle);

		gun_manager.addState(gunState::Idle, "04 idle", true);
		gun_manager.addState(gunState::Walk, "06 walk", true);
	}

	void updateGun(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, float dt, Matrix vp) {
		gun_manager.update(dt);
		if (gunAnimation.animationFinished() == true) {
			gunAnimation.resetAnimationTime();
		}
		Matrix W = Matrix::scaling(Vec3(0.008f, 0.008f, 0.008f)) * Matrix::translation(pos);
		gun.draw(core, psos, shaders, texM, &gunAnimation, vp, W);
	}

	void updateCam(Window& win, int _width, int _height, float dt) { //}, FPSCamera& camm) {
		//set up point p to track location of cursor across game window
		POINT p;
		GetCursorPos(&p);
		ScreenToClient(win.hwnd, &p);

		//bool to track if an edge was reached and the cursor needs to be reset that frame
		bool recentered = false;

		//extra variables to increment while cursur stays at the edge of the screen - help with 360 rotation of camera
		int deltax = 0;
		int deltay = 0;

		if (p.x <= 20) { //series of checks to see if cursor is at one of the edges
			p.x = 20; recentered = true; deltax = -5;
		}
		if (p.x >= _width - 20) {
			p.x = _width - 20; recentered = true;
			deltax = 5;
		}
		if (p.y <= 20) {
			p.y = 20; recentered = true; deltay = -5;
		}
		if (p.y >= _height - 20) {
			p.y = _height - 20; recentered = true; deltay = 5;
		}

		if (recentered) { //if the cursor has reached an edge, reset the cursor 
			POINT screenPos = p;
			ClientToScreen(win.hwnd, &screenPos);
			SetCursorPos(screenPos.x, screenPos.y);
		}

		trackMouse(win.mouseDeltaX, (win.mouseDeltaY)); //track mouse movement around screen
		trackMouse(deltax, deltay); //track how long mouse lingers at borders to aid in rotation

		//reset deltas
		win.mouseDeltaX = 0;
		win.mouseDeltaY = 0;

		bool moving = false;
		//track player input and move camera accordingly 
		if (win.keys[VK_RIGHT] == 1 || win.keys['D'] == 1) { 
			moveRight(dt); 
			posInsideBorder();
			moving = true;
		}
		if (win.keys[VK_LEFT] == 1 || win.keys['A'] == 1) { 
			moveLeft(dt); 
			posInsideBorder();
			moving = true;
		}
		if (win.keys[VK_UP] == 1 || win.keys['W'] == 1) { 
			moveForward(dt);
			posInsideBorder();
			moving = true;
		}
		if (win.keys[VK_DOWN] == 1 || win.keys['S'] == 1) { 
			moveBackward(dt); 
			posInsideBorder();
			moving = true;
		}

		if (!moving) { //if the player is NOT moving 
			gun_manager.switchStateBlended(gunState::Idle); //set gun to idle animation
		}
		else { //otherwise if the player IS moving
			gun_manager.switchStateBlended(gunState::Walk); //set gun to walk animation
		}
	}

	//update camera view based on mouse movement 
	float trackMouse(float change_x, float change_y) {
		LtoR -= change_x * sensitivity;
		UtoD -= change_y * sensitivity;

		//clamp to avoid flipping
		UtoD = clamp(UtoD, -89.0f, 89.0f);

		updateVectors();
		updateView();
		return LtoR;
	}

	//movement
	void moveForward(float dt) {
		pos += forward * (speed * dt);
		pos.y = 4.5; //lock y pos to keep movement on flat surface
		updateView();
	}

	void moveBackward(float dt) {
		pos -= forward * (speed * dt);
		pos.y = 4.5;
		updateView();
	}

	void moveRight(float dt) {
		pos -= right * (speed * dt);
		pos.y = 4.5;
		updateView();
	}

	void moveLeft(float dt) {
		pos += right * (speed * dt);
		pos.y = 4.5;
		updateView();
	}

	//recalculate camera direction vectors
	void updateVectors() {
		float cy = cosf(radians(LtoR));
		float sy = sinf(radians(LtoR));
		float cp = cosf(radians(UtoD));
		float sp = sinf(radians(UtoD));

		//convert LtoR + UtoD into forward vector
		forward = Vec3(cy * cp, sp, sy * cp).normalize();
		right = Cross(forward, Vec3(0, 1, 0)).normalize();
		up = Cross(right, forward).normalize();
	}

	//update view matrix
	void updateView() {
		view = Matrix::lookAt(pos, pos + forward, up);
	}

	//clamp the camera position within the border of the fences 
	void posInsideBorder() {
		pos.x = clamp(pos.x, -30.0f, 30.0f);
		pos.z = clamp(pos.z, -30.0f, 32.0f);
	}
};