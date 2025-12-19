#define _USE_MATH_DEFINES
#include <iostream>

#include <d3dcompiler.h>

//#include "Core.h"
//#include "Math.h"
#include "Animation.h"
#include "objects.h"

#include <string>
using namespace std;

#pragma comment(lib, "d3dcompiler.lib") 

struct animationSpec {
	std::string name;
	bool isLoop;
};

template <typename StateEnum>

struct blendingSpec {
	bool isBlending = false;
	float time = 0.0f;
	float duration = 0.3f;
	StateEnum previous;
};

template <typename StateEnum>

class animationManager {
public:
	AnimationInstance* instance;
	animatedModel* model;

	StateEnum _current;
	StateEnum _paused;
	StateEnum _default;

	std::map<StateEnum, animationSpec> spec;

	blendingSpec<StateEnum> blend;

	float animationSpeed = 1;

	void init(AnimationInstance* i, animatedModel* m, StateEnum defState) {
		instance = i;
		model = m;

		//set up default state
		_current = defState;
		_default = defState;
		_paused = defState;
	}

	//add an animation state
	void addState(StateEnum state, std::string gemName, bool isLoop) {
		spec[state] = { gemName, isLoop };
	}

	StateEnum fineCurrentState() {
		return _current;
	}

	//switch between states
	void switchState(StateEnum neww) {
		if (_current == neww) {
			return;
		}
		_current = neww;
		instance->resetAnimationTime();
	}

	//swtich between states WHILE blending 
	void switchStateBlended(StateEnum neww) {
		if (_current == neww) {
			return;
		}

		blend.previous = _current;
		_current = neww;

		blend.isBlending = true;
		blend.time = 0;

		instance->resetAnimationTime();
	}

	void pauseState(StateEnum neww) {
		if (_current == neww) {
			return;
		}

		_paused = _current;
		blend.previous = _current;
		_current = neww;

		blend.isBlending = true;
		blend.time = 0;

		instance->resetAnimationTime();
	}

	void unpauseState() {
		blend.previous = _current;
		_current = _paused;

		blend.isBlending = true;
		blend.time = 0;

		instance->resetAnimationTime();
	}

	void update(float dt) {
		//avoid crashes because of null pointers
		if (!instance) { return; }
		if (!instance->animation) { return; }

		animationSpec& current_animation = spec[_current];
		instance->update(current_animation.name, dt * animationSpeed);

		//check if animation has finished
		if (instance->animationFinished()) {
			if (!current_animation.isLoop) {
				switchState(_default); //if doesn't loop - go back to default
			}
			else { //otherwise loop animation 
				instance->resetAnimationTime();
			}
		}
	}

	//update with blending
	void updateBlending(float dt) {
		if (!instance) { return; }
		if (!instance->animation) { return; }

		animationSpec& current_animation = spec[_current];
		instance->updateBlended(current_animation.name, dt * animationSpeed);

		//track blending progress
		if (instance->isBlending) {
			blend.isBlending = true;
			blend.time = instance->blendTime;
		}
		else {
			blend.isBlending = false;
			blend.time = 0;
		}

		if (instance->animationFinished()) {
			if (current_animation.isLoop) { //loop animation if required 
				instance->resetAnimationTime();
			}
		}
	}

	//a version of update that does not set animation back to default 
	void update2(float dt) {
		if (!instance) { return; }
		if (!instance->animation) { return; }

		animationSpec& current_animation = spec[_current];
		instance->update(current_animation.name, dt * animationSpeed);

		if (instance->animationFinished()) {
			if (current_animation.isLoop) { //if animation has isLoop set to true, it will loop animation 
				instance->resetAnimationTime();
			}
		}
	}
};

enum class duckState {
	Eat, Forward, Backward, Sit, Sitting, Stand, Idle
};

class Ducks {
public:
	animatedModel duckA;
	AnimationInstance duckA_instance;
	animationManager<duckState> duckA_manager;

	animatedModel duckB;
	AnimationInstance duckB_instance;
	animationManager<duckState> duckB_manager;

	animatedModel duckC;
	AnimationInstance duckC_instance;

	//variables to track progress through animations 
	float counter = 0;
	int sequence = 1;

	//variables for duckA movement
	float move = 25;
	float startPos;
	float targetPos;
	float progress;
	float duration;

	//variables for duckB sway movement 
	float swayTime = 0;
	float swaySpeed = 0;
	float swayAngle = M_PI / 2;

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM) {
		//create duck A - multi-colour duck
		duckA.init(core, psos, shaders, texM, "Resources/Models/Duck-mixed.gem");
		duckA_instance.init(&duckA.mesh.animation, 0);
		duckA_manager.init(&duckA_instance, &duckA, duckState::Eat);

		//add states for duck A
		duckA_manager.addState(duckState::Eat, "bird eating", true);
		duckA_manager.addState(duckState::Forward, "bird walk forward", true);
		duckA_manager.addState(duckState::Backward, "bird walk backwards", true);
		duckA_manager.addState(duckState::Sit, "bird stand to sit", false);
		duckA_manager.addState(duckState::Sitting, "bird idle sitting", true);
		duckA_manager.addState(duckState::Stand, "bird sit to stand", false);
		duckA_manager.addState(duckState::Idle, "bird idle", true);

		//create duck B - white duck
		duckB.init(core, psos, shaders, texM, "Resources/Models/Duck-white.gem");
		duckB_instance.init(&duckB.mesh.animation, 0);
		duckB_manager.init(&duckB_instance, &duckB, duckState::Idle);

		//add states for duck B
		duckB_manager.addState(duckState::Eat, "swim eating", true);
		duckB_manager.addState(duckState::Forward, "swim forward", true);
		duckB_manager.addState(duckState::Idle, "swim idle", true);

		//create duck C - another multicolour duck
		duckC.init(core, psos, shaders, texM, "Resources/Models/Duck-mixed.gem");
		duckC_instance.init(&duckC.mesh.animation, 0);
	}

	void update(float dt, Window& win) {
		//increment counter by window timer to progress animations accordingly
		counter += dt;

		//using switch to cycle through 10 stages of animations 
		switch (sequence) {
		case 1:
			if (counter >= 15) { //after 15 seconds roughly 
				duckA_manager.switchStateBlended(duckState::Forward); //switch duck A to moving forward

				//set initial movement variables for duck
				startPos = 25;
				targetPos = 23;
				progress = 0;
				duration = 2;

				counter = 0;
				sequence = 2;
			}
			break;
		case 2:
			//interpolate forward movement
			progress += dt / duration;
			progress = std::min(progress, 1.0f);
			move = lerp(startPos, targetPos, progress);

			if (progress >= 1.0f) { //once interpolation is finished, switch to idle animation
				duckA_manager.switchStateBlended(duckState::Idle);
				counter = 0;
				sequence = 3;
			}
			break;
		case 3:
			if (counter >= 1) {
				duckA_manager.switchStateBlended(duckState::Eat);
				duckB_manager.switchStateBlended(duckState::Eat); //trigger duck B's first change 
				counter = 0;
				sequence = 4;
			}
			break;
		case 4:
			if (counter >= 5) {
				duckA_manager.switchStateBlended(duckState::Idle);
				duckB_manager.switchStateBlended(duckState::Idle); //switch duck B back to Idle
				counter = 0;
				sequence = 5;
			}
			break;
		case 5:
			if (counter >= 1) {
				duckA_manager.switchStateBlended(duckState::Backward);

				//set movement variables to return to origin
				startPos = 23;
				targetPos = 25;
				progress = 0;
				duration = 2;

				counter = 0;
				sequence = 6;
			}
			break;
		case 6:
			//interpolate backwards movement
			progress += dt / duration;
			progress = std::min(progress, 1.0f);
			move = lerp(startPos, targetPos, progress);

			if (progress >= 1.0f) { //once interpolation is finished, switch to idle animation
				duckA_manager.switchStateBlended(duckState::Idle);
				counter = 0;
				sequence = 7;
			}
			break;
		case 7:
			if (counter >= 1) {
				duckA_manager.switchStateBlended(duckState::Sit);
				duckB_manager.switchStateBlended(duckState::Eat);
				sequence = 8;
			}
			break;
		case 8:
			//no counter check here as it just waits for sit animation to finish
			if (duckA_manager.instance->animationAlmostFinished()) {
				duckA_manager.switchState(duckState::Sitting); //then immediately sets sitting animation
				sequence = 9;
				counter = 0;
			}
			break;
		case 9:
			if (counter >= 5) {
				duckA_manager.switchState(duckState::Stand);
				duckB_manager.switchStateBlended(duckState::Idle);
				sequence = 10;
			}
			break;
		case 10:
			//again wait for sit animation to finish
			if (duckA_manager.instance->animationFinished()) {
				duckA_manager.switchState(duckState::Eat); //then immediately sets eating animation
				sequence = 1;
				counter = 0;
			}
			break;
		}

		//update duck B sway
		swayTime += dt * swaySpeed;

		//update both ducks for current animation per frame
		duckA_manager.updateBlending(dt);
		duckB_manager.updateBlending(dt);
		duckC_instance.update("bird swim idle", dt);
		if (duckC_instance.animationFinished() == true) { duckC_instance.resetAnimationTime(); }
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, Matrix& vp) {
		Matrix W;

		//use 'W' matrix to translate duck A by vec3 including move variable (set by lerp) then draw duck at updated position
		W = Matrix::scaling(Vec3(0.02f, 0.02f, 0.02f)) * Matrix::translation(Vec3(26, 0, move));
		duckA.draw(core, psos, shaders, texM, duckA_manager.instance, vp, W);

		//use sine wave to calculate angle of duck B during sway movement 
		float sway = sinf(swayTime) * (swayAngle * 0.5f);
		W = Matrix::scaling(Vec3(0.02f, 0.02f, 0.02f)) * Matrix::rotY(sway) * Matrix::translation(Vec3(20.2f, 0.0f, 21.8f));
		duckB.draw(core, psos, shaders, texM, duckB_manager.instance, vp, W);

		W = Matrix::scaling(Vec3(0.012f, 0.012f, 0.012f)) * Matrix::rotY(-(M_PI)) * Matrix::translation(Vec3(16.2f, 0.0f, 22.8f));
		duckC.draw(core, psos, shaders, texM, &duckC_instance, vp, W);
	}
};

enum class trexState {
	Idle, Walk, Run, Roar, Attack, Die
};

class tRex {
public:
	animatedModel m;
	AnimationInstance a_instance;
	animationManager<trexState> a_manager;

	//variables for t-rex movement
	Vec3 pos;

	float radius = 20;
	float currentAngle = 0.0;
	float startAngle = 0.0;
	float targetAngle = 0.0;
	float speed = 0.0;
	float facing = 0.0;

	float progress;
	float cur_prog;
	float duration;

	float counter = 0;
	int sequence = 1;
	int cur_seq;

	bool angry = false;

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM) {
		m.init(core, psos, shaders, texM, "Resources/Models/TRex.gem");
		a_instance.init(&m.mesh.animation, 0);
		a_manager.init(&a_instance, &m, trexState::Idle);

		a_manager.addState(trexState::Idle, "idle", true);
		a_manager.addState(trexState::Walk, "walk", true);
		a_manager.addState(trexState::Run, "run", true);
		a_manager.addState(trexState::Roar, "roar", false);
		a_manager.addState(trexState::Attack, "attack", false);
		a_manager.addState(trexState::Die, "death", false);
	}

	void update(float dt, Window& win) {
		if (!angry) {
			counter += dt;

			//using switch to cycle through stages of animations 
			switch (sequence) {
			case 1:
				if (counter >= 3) { //after 3 seconds roughly 
					a_manager.switchStateBlended(trexState::Walk); //switch trex to walking state
					//set initial movement variables for duck
					startAngle = currentAngle;
					targetAngle = currentAngle + M_PI; // walk half circle
					progress = 0;
					duration = 15.0f;

					counter = 0;
					sequence = 2;
				}
				break;
			case 2:
				//interpolate circlular movement
				progress += dt / duration;
				progress = std::min(progress, 1.0f);
				currentAngle = lerp(startAngle, targetAngle, progress);
				facing = currentAngle + (M_PI / 2) * 0.5f;

				if (progress >= 1.0f) { //half way - switch to idle animation
					a_manager.switchStateBlended(trexState::Idle);
					counter = 0;
					sequence = 3;
				}
				break;
			case 3:
				if (counter >= 5) {
					a_manager.switchStateBlended(trexState::Walk); //switch trex BACK to walking state

					startAngle = currentAngle;
					targetAngle = currentAngle + M_PI;
					progress = 0;
					duration = 15.0f;

					counter = 0;
					sequence = 4;
				}
				break;
			case 4:
				progress += dt / duration;
				progress = std::min(progress, 1.0f);
				currentAngle = lerp(startAngle, targetAngle, progress);
				facing = currentAngle + (M_PI / 2) * 0.5f;

				if (progress >= 1.0f) { //finished circle - switch to idle animation
					a_manager.switchStateBlended(trexState::Idle);
					counter = 0;
					sequence = 1;
				}
				break;
			}
		}
		else {
			if (a_manager._current != trexState::Roar) {
				a_manager.switchStateBlended(trexState::Roar);
				sequence = 1; 
				counter = 0;
				if (a_manager.instance->animationFinished()) {
					angry = false;
				}
			}
		}
		a_manager.update(dt);
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, Matrix& vp) {
		pos.x = cos(currentAngle) * radius;
		pos.y = 0.0f;
		pos.z = sin(currentAngle) * radius;

		Matrix W = Matrix::scaling(Vec3(0.015f, 0.015f, 0.015f)) * Matrix::rotY(facing) * Matrix::translation(pos);

		m.draw(core, psos, shaders, texM, a_manager.instance, vp, W);
	}
};