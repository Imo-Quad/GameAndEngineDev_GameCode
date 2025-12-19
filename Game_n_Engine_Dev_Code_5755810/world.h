#include <d3dcompiler.h>

#include "Core.h"
//#include "Math.h"
#include "MyWindow.h"
#include "State.h"
#include "Shader.h"
#include "timer.h"

#include "playerFPS.h"


#include <string>
using namespace std;

#pragma comment(lib, "d3dcompiler.lib") 

//structure for tree positions
struct TreePos {
	float x;
	float z;
};

//structure for collision box
struct AABB {
	Vec3 min;
	Vec3 max;
};

class world {
public:
	sphere skyy;
	//cube sky2;
	tile floor;
	tile water;

	staticInstancedModel wall1a;
	staticInstancedModel wall1b;
	staticInstancedModel wall2a;
	staticInstancedModel wall2b;

	staticInstancedModel flowers;
	staticInstancedModel grass;
	staticInstancedModel grass2;
	staticInstancedModel beechTrees;
	staticInstancedModel pineTrees;
	staticInstancedModel pine2Trees;
	staticInstancedModel oakTrees;

	staticModel willowTree;
	staticModel barrel;
	staticModel box;
	staticModel building;
	staticModel watertower;
	staticModel tower;

	tRex rex;
	Ducks ducks;

	float xCoordinates[50];
	float zCoordinates[50];
	float xCoors_for_collide[86];
	float zCoors_for_collide[86];

	float treeRadius = 0.5;
	std::vector<AABB> treeBoxes;

	world(Core* core, Shaders* shaders, PSOManager* psos, TextureManager* texM) {
		//sky box
		skyy.init(core, psos, shaders, 100, 100, 100.0f, texM, "Resources/Models/Textures/sky.jpg");
		//std:string faces[6] = { "sky_right.png","sky_left.png","sky_top.png","sky_bottom.png","sky_front.png","sky_back.png" };
		//sky2.init(core, psos, shaders, texM, faces);

		//floor
		fillCoorArrays(1);
		floor.init(core, psos, shaders, texM, "Resources/Models/Textures/ground.jpg", 46, xCoordinates, zCoordinates, "ground");
		fillCoorArrays(3);
		water.init(core, psos, shaders, texM, "Resources/Models/Textures/water.jpg", 4, xCoordinates, zCoordinates, "water");

		//walls
		fillCoorArrays(5);
		wall1a.init(core, psos, shaders, texM, "Resources/Models/wall_008.gem", 18, xCoordinates, zCoordinates, false, false);
		fillCoorArrays(7);
		wall1b.init(core, psos, shaders, texM, "Resources/Models/wall_010.gem", 18, xCoordinates, zCoordinates, false, false);
		fillCoorArrays(9);
		wall2a.init(core, psos, shaders, texM, "Resources/Models/wall_008.gem", 18, xCoordinates, zCoordinates, true, false);
		fillCoorArrays(11);
		wall2b.init(core, psos, shaders, texM, "Resources/Models/wall_010.gem", 18, xCoordinates, zCoordinates, true, false);

		//plants
		fillCoorArrays(13);
		flowers.init(core, psos, shaders, texM, "Resources/Models/flower1.gem", 50, xCoordinates, zCoordinates, false, false);
		fillCoorArrays(15);
		grass.init(core, psos, shaders, texM, "Resources/Models/grass_008.gem", 20, xCoordinates, zCoordinates, false, false);
		fillCoorArrays(17);
		grass2.init(core, psos, shaders, texM, "Resources/Models/grass_007.gem", 30, xCoordinates, zCoordinates, false, false);
		
		//first fill coordinate arrays for instancing to place trees at specific locations
		//next fill collision coordinate arrays to help with creating collision boxes around every instance of tree
		//finally initialise that instancing of tree type 

		fillCoorArrays(19);  
		fillCollisionArray(20, 0);
		beechTrees.init(core, psos, shaders, texM, "Resources/Models/beech.gem", 20, xCoordinates, zCoordinates, false, false);
		fillCoorArrays(21); 
		fillCollisionArray(20, 20);
		pineTrees.init(core, psos, shaders, texM, "Resources/Models/pine1.gem", 20, xCoordinates, zCoordinates, false, false);
		fillCoorArrays(23);
		fillCollisionArray(10, 40);
		pine2Trees.init(core, psos, shaders, texM, "Resources/Models/pine3.gem", 10, xCoordinates, zCoordinates, false, false);
		fillCoorArrays(25);
		fillCollisionArray(36, 50);
		oakTrees.init(core, psos, shaders, texM, "Resources/Models/willow.gem", 36, xCoordinates, zCoordinates, false, true);

		//once all trees have been creates - set up collision boxes for all of them
		setAllTreeCollisionBoxes(86); 

		//delete xCoordinates[];
		//delete zCoordinates[];

		//static solo objects
		barrel.init(core, psos, shaders, texM, "Resources/Models/barrel_003.gem");
		box.init(core, psos, shaders, texM, "Resources/Models/box_020.gem");
		building.init(core, psos, shaders, texM, "Resources/Models/barracks_001.gem");
		watertower.init(core, psos, shaders, texM, "Resources/Models/water_tower_001.gem");
		tower.init(core, psos, shaders, texM, "Resources/Models/tower_005.gem");
		willowTree.init(core, psos, shaders, texM, "Resources/Models/willow.gem");

		//animated complex objects/ characters
		rex.init(core, psos, shaders, texM);
		ducks.init(core, psos, shaders, texM);
	}

	void fillWorld(Core* core, Shaders* shaders, PSOManager* psos, TextureManager* texM, Window& win, Matrix vp, float dt, FPSCamera* camm) {
		//draw floor 
		floor.draw(core, psos, shaders, texM, vp, 46);
		water.draw(core, psos, shaders, texM, vp, 4);

		skyy.draw(core, psos, shaders, texM, vp);
		//sky2.draw(core, psos, shaders, texM, vp);

		//draw instanced static objects - trees
		wall1a.draw(core, psos, shaders, texM, vp, 18);
		wall1b.draw(core, psos, shaders, texM, vp, 18);
		wall2a.draw(core, psos, shaders, texM, vp, 18);
		wall2b.draw(core, psos, shaders, texM, vp, 18);
		flowers.draw(core, psos, shaders, texM, vp, 50);
		grass.draw(core, psos, shaders, texM, vp, 20);
		grass2.draw(core, psos, shaders, texM, vp, 30);
		beechTrees.draw(core, psos, shaders, texM, vp, 20);
		pineTrees.draw(core, psos, shaders, texM, vp, 20);
		pine2Trees.draw(core, psos, shaders, texM, vp, 10);
		oakTrees.draw(core, psos, shaders, texM, vp, 36);

		Matrix W; //set up matrix to scale solo objects

		//draw solo static objects
		W = Matrix::scaling(Vec3(0.03f, 0.04f, 0.03f)) * Matrix::translation(Vec3(40.0f, 0.0f, -53.0f));
		willowTree.draw(core, psos, shaders, texM, vp, W);
		W = Matrix::scaling(Vec3(0.021f, 0.025f, 0.021f)) * Matrix::translation(Vec3(25.7f, 0.0f, 32.7f));
		barrel.draw(core, psos, shaders, texM, vp, W);
		W = Matrix::scaling(Vec3(0.021f, 0.025f, 0.021f)) * Matrix::translation(Vec3(30.50f, 0.0f, 36.5f));
		box.draw(core, psos, shaders, texM, vp, W);
		W = Matrix::scaling(Vec3(0.015f, 0.02f, 0.015f)) * Matrix::rotY(M_PI) * Matrix::translation(Vec3(13.0f, 0.0f, 59.0f));
		building.draw(core, psos, shaders, texM, vp, W);
		W = Matrix::scaling(Vec3(0.03f, 0.03f, 0.03)) * Matrix::translation(Vec3(-25.0f, 0.0f, -25.0f));
		watertower.draw(core, psos, shaders, texM, vp, W);
		W = Matrix::scaling(Vec3(0.03f, 0.03f, 0.03)) * Matrix::translation(Vec3(25.0f, 0.0f, -40.0f));
		tower.draw(core, psos, shaders, texM, vp, W);

		rex.update(dt, win);
		rex.draw(core, psos, shaders, texM, vp);

		ducks.update(dt, win);
		ducks.draw(core, psos, shaders, texM, vp);

		//create a collision box around player with camera's position vector
		AABB playerBox = playerCollisionBox(camm->pos);
		AABB trexBox = trexCollisionBox(rex.pos);

		if (playerVsOther(playerBox, trexBox)) {
			rex.angry = true;
		}
		else {
			rex.angry = false;
		}

		//for every instance of tree - check if player is colliding
		for (int k = 0; k < 86; k++) {
			if (playerVsOther(playerBox, treeBoxes[k])) {
				pushPlayer(playerBox, treeBoxes[k], camm);
				playerBox = playerCollisionBox(camm->pos); //update player's collision box to back back as well
			}
		}
	}

	void fillCoorArrays(int line) {
		//open instanced coordinates txt file in read only 
		std::ifstream file("Resources/InstancedCoordinates.txt");

		//clear arrays
		for (int i = 0; i < 50; i++) {
			xCoordinates[i] = 0;
			zCoordinates[i] = 0;
		}

		std::string lineText;
		int l = 0;
		int index;

		while (std::getline(file, lineText)) { //loop through every line in file
			l++;
			if (l == line) { //begin once the target line is reached 
				index = 0;
				std::string number;

				for (char c : lineText) {
					if (c == ',') { //seperate values with a comma
						xCoordinates[index++] = std::stof(number); //use string to float function to add only floats to x array
						number.clear(); //delete data held in number 
					}
					else { number += c; } //if c isnt a comma, add it as a number
				}

				if (!number.empty()) { //handles last number on line as c wont encounter another comma 
					xCoordinates[index] = std::stof(number); //but the last number still needs storing
				}
			}

			if (l == line + 1) { //once x array is fill, move onto the very next line to do same for z
				index = 0;
				std::string number;

				for (char c : lineText) {
					if (c == ',') {
						zCoordinates[index++] = std::stof(number);
						number.clear();
					}
					else { number += c; }
				}

				if (!number.empty()) {
					zCoordinates[index] = std::stof(number);
				}

				break; //stop reading file once both required lines have been read
			}
		}
	}

	//add to the x and z coordinate arrays for collisions
	void fillCollisionArray(int numInstances, int counter) {
		//counter keeps place in array so multiple calls wont overwrite data already loaded into array
		int c = counter; 
		//for all instances of this particular call - add their x and z coors to the x and z collide arrays 
		for (int i = 0; i < numInstances; i++) {
			xCoors_for_collide[c] = xCoordinates[i];
			zCoors_for_collide[c] = zCoordinates[i];
			c++;
		}
	}

	//create a single collision box around a tree using its x and z coordinates 
	AABB createTreeCollisionBox(float x, float z) {
		AABB box;
		box.min = Vec3(x - treeRadius, 0.0, z - treeRadius);
		box.max = Vec3(x + treeRadius,	5.0, z + treeRadius);
		return box;
	}

	//populate treeBoxes vector with all of the collision boxes for all trees 
	void setAllTreeCollisionBoxes(int count) {
		for (int i = 0; i < count; ++i) {
			treeBoxes.push_back(createTreeCollisionBox(xCoors_for_collide[i], zCoors_for_collide[i]));
		}
	}

	//create player collision box based on camera pos inputted 
	AABB playerCollisionBox(Vec3& pos) {
		float playerRadius = 0.5f;
		return { Vec3(pos.x - playerRadius, 0, pos.z - playerRadius), Vec3(pos.x + playerRadius, 5, pos.z + playerRadius)};
	}

	AABB trexCollisionBox(Vec3& pos) {
		float trexRadius = 8.0f;
		return { Vec3(pos.x - trexRadius, 0, pos.z - trexRadius), Vec3(pos.x + trexRadius, 5, pos.z + trexRadius) };
	}

	//return's true if player's collision box overlaps with any of the tree's collision boxes 
	bool playerVsOther(AABB& player, const AABB& tree) {
		return (player.max.x > tree.min.x && player.min.x < tree.max.x && player.max.z > tree.min.z && player.min.z < tree.max.z);
	}

	//if collision is true - push player away from object to prevent them from passing through 
	void pushPlayer(AABB& player, const AABB& tree, FPSCamera* camm) {
		//first calculate potential overlap of x and z
		float overlapX = std::min(player.max.x - tree.min.x, tree.max.x - player.min.x);
		float overlapZ = std::min(player.max.z - tree.min.z, tree.max.z - player.min.z);

		//next calculate shortest path around object - aka is it better to push player on z or x axis 
		if (overlapX < overlapZ) {
			float dir = (((player.min.x + player.max.x) * 0.5f) < ((tree.min.x + tree.max.x) * 0.5f)) ? -1.0f : 1.0f;
			camm->pos.x += dir * overlapX; //update player position based on direction and overlap 
		}
		else {
			float dir = (((player.min.z + player.max.z) * 0.5f) < ((tree.min.z + tree.max.z) * 0.5f)) ? -1.0f : 1.0f;
			camm->pos.z += dir * overlapZ;
		}
	}
};