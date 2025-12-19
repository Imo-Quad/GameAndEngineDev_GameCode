#define _USE_MATH_DEFINES
#include <iostream>

#include <d3dcompiler.h>

#include "Core.h"
//#include "Math.h"
#include "MyWindow.h"
#include "State.h"
#include "Shader.h"
#include "timer.h"
//#include "objects.h"
#include "playerFPS.h"
#include "world.h"

#include <string>
using namespace std;

#pragma comment(lib, "d3dcompiler.lib") 

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) {

	//create window
	Window win;
	float WIDTH = 1080.0f; float HEIGHT = 607.50f;
	win.Init(WIDTH, HEIGHT, "Game Window");

	//create graphics engine with window handle 
	Core core;
	core.init(win.hwnd, WIDTH, HEIGHT);

	//create a timer
	Timer timer;
	float dt;
	float t = 0;

	//create an instance of shader, state and texture manager classes 
	Shaders shaders;
	PSOManager psos;
	TextureManager texM;

	//create camera
	FPSCamera camm;
	camm.init(&core, &psos, &shaders, &texM);

	world myworld(&core, &shaders, &psos, &texM);

	while (1) {
		//begin frame 
		//core.resetCommandList(); 
		core.beginFrame();

		//check for window inputs 
		win.processMessages();

		//increment timer 
		dt = timer.dt();
		t += dt;

		//update camera to check for user input 
		camm.updateCam(win, WIDTH, HEIGHT, dt);

		//if escape key is pressed, exit program 
		if (win.keys[VK_ESCAPE] == 1) { break; }

		//compute projection matrix for camera
		Matrix proj = Matrix::perspective(0.1f, 10000.0f, WIDTH / HEIGHT, 60.0f);

		//compute final view point matrix for rendering
		Matrix vp = camm.view * proj;

		//update shaders 
		shaders.updateConstantVS("staticModel", "staticMeshBuffer", "VP", &vp);
		core.beginRenderPass();

		//fill world 
		myworld.fillWorld(&core, &shaders, &psos, &texM, win, vp, dt, &camm);

		//update fps (ie.gun)
		camm.updateGun(&core, &psos, &shaders, &texM, dt, vp);

		//finish frame
		core.finishFrame();
	}
	core.flushGraphicsQueue();
}