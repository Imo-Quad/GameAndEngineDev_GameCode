#pragma once

#include <string>
#include <vector>
#include <map>

#include "Math.h"

//structure for individual bone 
struct Bone {
	std::string name;
	Matrix offset;
	int parentIndex;
};

//structure for whole skeleton of character
struct Skeleton {
	std::vector<Bone> bones;
	Matrix globalInverse;
	int findBone(std::string name)
	{
		for (int i = 0; i < bones.size(); i++) {
			if (bones[i].name == name) { return i; }
		}
		return -1;
	}
};

struct AnimationFrame {
	std::vector<Vec3> positions;
	std::vector<Quaternion> rotations;
	std::vector<Vec3> scales;
};

//this holds rescaled times
struct AnimationSequence {
	std::vector<AnimationFrame> frames;
	float ticksPerSecond;

	Vec3 interpolate(Vec3 p1, Vec3 p2, float t) {
		return ((p1 * (1.0f - t)) + (p2 * t));
	}
	Quaternion interpolate(Quaternion q1, Quaternion q2, float t) {
		return Quaternion::slerp(q1, q2, t);
	}

	float duration() {
		return ((float)frames.size() / ticksPerSecond);
	}

	void calcFrame(float t, int& frame, float& interpolationFact) {
		interpolationFact = t * ticksPerSecond;
		frame = (int)floorf(interpolationFact);
		interpolationFact = interpolationFact - (float)frame;
		frame = std::min(frame, (int)(frames.size() - 1));
	}

	bool running(float t) {
		if ((int)floorf(t * ticksPerSecond) < frames.size()) {
			return true;
		}
		return false;
	}

	int nextFrame(int frame) {
		return std::min(frame + 1, (int)(frames.size() - 1));
	}

	Matrix interpolateBoneToGlobal(Matrix* matrices, int baseFrame, float interpolationFact, Skeleton* skeleton, int boneIndex) {
		Matrix scale = Matrix::scaling(interpolate(frames[baseFrame].scales[boneIndex], frames[nextFrame(baseFrame)].scales[boneIndex], interpolationFact));
		Matrix rotation = interpolate(frames[baseFrame].rotations[boneIndex], frames[nextFrame(baseFrame)].rotations[boneIndex], interpolationFact).toMatrix();
		Matrix translation = Matrix::translation(interpolate(frames[baseFrame].positions[boneIndex], frames[nextFrame(baseFrame)].positions[boneIndex], interpolationFact));
		Matrix local = scale * rotation * translation;
		if (skeleton->bones[boneIndex].parentIndex > -1) {
			Matrix global = local * matrices[skeleton->bones[boneIndex].parentIndex];
			return global;
		}
		return local;
	}
};

class Animation {
public:
	std::map<std::string, AnimationSequence> animations;
	Skeleton skeleton;

	int bonesSize() {
		return skeleton.bones.size();
	}

	void calcFrame(std::string name, float t, int& frame, float& interpolationFact) {
		animations[name].calcFrame(t, frame, interpolationFact);
	}

	Matrix interpolateBoneToGlobal(std::string name, Matrix* matrices, int baseFrame, float interpolationFact, int boneIndex) {
		return animations[name].interpolateBoneToGlobal(matrices, baseFrame, interpolationFact, &skeleton, boneIndex);
	}

	void calcTransforms(Matrix* matrices, Matrix coordTransform) {
		for (int i = 0; i < bonesSize(); i++) {
			matrices[i] = skeleton.bones[i].offset * matrices[i] * skeleton.globalInverse * coordTransform;
		}
	}

	bool hasAnimation(std::string name) {
		if (animations.find(name) == animations.end()) {
			return false;
		}
		return true;
	}
};

class AnimationInstance {
public:
	Animation* animation;
	std::string usingAnimation;

	std::string previousAnimation; //add 'previous' animation variable to aid in blending 

	float t;
	float prev_t; //previous time to aid in blending as well

	bool isBlending = false;
	float blendTime = 0.0;
	float blendDuration = 0.2; //how long does the blend last 

	Matrix matrices[256]; //this is defined as 256 to match the maximum number in the shader
	Matrix matricesPose[256]; //this is to store transforms needed for finding bone positions
	Matrix coordTransform;

	void init(Animation* _animation, int fromYZX) {
		animation = _animation;
		if (fromYZX == 1) {
			memset(coordTransform.a, 0, 16 * sizeof(float));
			coordTransform.a[0][0] = 1.0f;
			coordTransform.a[2][1] = 1.0f;
			coordTransform.a[1][2] = -1.0f;
			coordTransform.a[3][3] = 1.0f;
		}
	}
	//regular update
	void update(std::string name, float dt) {
		if (name == usingAnimation) {
			t += dt;
		}
		else {
			usingAnimation = name;
			t = 0;
		}
		if (animationFinished() == true) {
			return;
		}

		int frame =0;
		float interpolationFact = 0;
		animation->calcFrame(name, t, frame, interpolationFact);

		for (int i = 0; i < animation->bonesSize(); i++) {
			matrices[i] = animation->interpolateBoneToGlobal(name, matrices, frame, interpolationFact, i);
		}

		animation->calcTransforms(matrices, coordTransform);
	}
	//update for blending animations 
	void updateBlended(const std::string& name, float dt) {
		//store current animation as previous before updating 
		if (name != usingAnimation) { //if name is not equal to current animation
			previousAnimation = usingAnimation; //set previous animation to current animation
			prev_t = t;

			usingAnimation = name; //then update current animation to name 
			t = 0.0;

			isBlending = true; //this means a switch between animations has happened so set isBlending to true
			blendTime = 0.0;
		}
		else { //if switch doesnt happen that frame, just update time 
			t += dt;
			if (isBlending) { //but if in middle of blending, update previous time too 
				prev_t += dt;
			}
		}

		//check if blend time has exceeded blend duration
		if (isBlending) {
			blendTime += dt;
			if (blendTime >= blendDuration) {
				isBlending = false; //if it has, return isBlending to false 
			}
		}

		//sample animation frames
		int frameA = 0;
		int frameB = 0;
		float interpolationA = 0.0;
		float interpolationB = 0.0;

		animation->calcFrame(name, t, frameA, interpolationA);

		if (isBlending && animation->hasAnimation(previousAnimation)) {
			animation->calcFrame(previousAnimation, prev_t, frameB, interpolationB);
		}

		//build bone matrices with blending
		float alpha = isBlending ? (blendTime / blendDuration) : 1.0f;
		alpha = std::min(alpha, 1.0f);

		for (int i = 0; i < animation->bonesSize(); i++) { //loop for all bones to calculate how animation effects each one 
			//current animation matrices
			Matrix current_matrices = animation->interpolateBoneToGlobal(usingAnimation, matrices, frameA, interpolationA, i);

			if (isBlending && animation->hasAnimation(previousAnimation)) {
				//previous animation matrices 
				Matrix previous_matrices = animation->interpolateBoneToGlobal(previousAnimation, matrices, frameB, interpolationB, i);

				//blend the two poses using lerp
				matrices[i] = Matrix::Lerp(previous_matrices, current_matrices, alpha); //alpha for time 
			}
			else {
				matrices[i] = current_matrices;
			}
		}

		//transform to model space
		animation->calcTransforms(matrices, coordTransform);
	}


	void resetAnimationTime() { t = 0; }

	bool animationFinished() {
		if (t > animation->animations[usingAnimation].duration()) {
			return true;
		}
		return false;
	}

	bool animationAlmostFinished() {
		if (t+1 > animation->animations[usingAnimation].duration()) {
			return true;
		}
		return false;
	}

	Matrix findWorldMatrix(std::string boneName) {
		int boneID = animation->skeleton.findBone(boneName);
		std::vector<int> boneChain;
		int ID = boneID;

		while (ID != -1) {
			boneChain.push_back(ID);
			ID = animation->skeleton.bones[ID].parentIndex;
		}

		int frame = 0;
		float interpolationFact = 0;
		animation->calcFrame(usingAnimation, t, frame, interpolationFact);
		for (int i = boneChain.size() - 1; i > -1; i = i - 1) {
			matricesPose[boneChain[i]] = animation->interpolateBoneToGlobal(usingAnimation, matricesPose, frame, interpolationFact, boneChain[i]);
		}

		return (matricesPose[boneID] * coordTransform);
	}
};