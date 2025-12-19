#pragma once

#include "Core.h"
//#include "Math.h"
#include "Mesh.h"
#include "State.h"
#include "Shader.h"
#include "Textures.h"

class tile {
public:
	tileInstanceMesh mesh;
	std::string tName;

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, std::string filename, UINT numInstances, float xCoors[], float zCoors[], std::string texName) {
		tName = texName;
		mesh.init(core, filename, texM, numInstances, xCoors, zCoors, tName);
		texM->load(core, tName, filename);
		shaders->load(core, "tile", "Resources/Shaders/VSInstances.txt", "Resources/Shaders/PSTextures.txt");
		psos->createPSO(core, "tilePSO", shaders->find("tile")->vs, shaders->find("tile")->ps, VertexLayoutCache::getStaticInstancedLayout());
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, Matrix& vp, UINT numInstances) {
		shaders->updateConstantVS("tile", "staticMeshBuffer", "VP", &vp);
		for (int i = 0; i < mesh.meshes.size(); i++) {
			shaders->updateTexturePS(core, "tile", tName, texM->getIndex(mesh.texFiles[i]));
		}
		shaders->apply(core, "tile");
		psos->bind(core, "tilePSO");
		mesh.draw(core, numInstances);
	}
};

class cube {
public:
	meshBase mesh;

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, const std::string facefiles[6]) {
		std::vector<SKY_VERTEX> vertices;
		Vec3 p0 = Vec3(-1.0f, -1.0f, -1.0f);
		Vec3 p1 = Vec3(1.0f, -1.0f, -1.0f);
		Vec3 p2 = Vec3(1.0f, 1.0f, -1.0f);
		Vec3 p3 = Vec3(-1.0f, 1.0f, -1.0f);
		Vec3 p4 = Vec3(-1.0f, -1.0f, 1.0f);
		Vec3 p5 = Vec3(1.0f, -1.0f, 1.0f);
		Vec3 p6 = Vec3(1.0f, 1.0f, 1.0f);
		Vec3 p7 = Vec3(-1.0f, 1.0f, 1.0f);

		vertices.push_back({ p0 });		vertices.push_back({ p1 });		vertices.push_back({ p2 });
		vertices.push_back({ p3 });		vertices.push_back({ p5 });		vertices.push_back({ p4 });
		vertices.push_back({ p7 });		vertices.push_back({ p6 });		vertices.push_back({ p4 });
		vertices.push_back({ p0 });		vertices.push_back({ p3 });		vertices.push_back({ p7 });

		vertices.push_back({ p1 });		vertices.push_back({ p5 });		vertices.push_back({ p6 });
		vertices.push_back({ p2 });		vertices.push_back({ p3 });		vertices.push_back({ p2 });
		vertices.push_back({ p6 });		vertices.push_back({ p7 });		vertices.push_back({ p4 });
		vertices.push_back({ p5 });		vertices.push_back({ p1 });		vertices.push_back({ p0 });

		std::vector<unsigned int> indices;
		indices.push_back(0);	indices.push_back(1);	indices.push_back(2);
		indices.push_back(0);	indices.push_back(2);	indices.push_back(3);
		indices.push_back(4);	indices.push_back(5);	indices.push_back(6);
		indices.push_back(4);	indices.push_back(6);	indices.push_back(7);
		indices.push_back(8);	indices.push_back(9);	indices.push_back(10);
		indices.push_back(8);	indices.push_back(10);	indices.push_back(11);
		indices.push_back(12);	indices.push_back(13);	indices.push_back(14);
		indices.push_back(12);	indices.push_back(14);	indices.push_back(15);
		indices.push_back(16);	indices.push_back(17);	indices.push_back(18);
		indices.push_back(16);	indices.push_back(18);	indices.push_back(19);
		indices.push_back(20);	indices.push_back(21);	indices.push_back(22);
		indices.push_back(20);	indices.push_back(22);	indices.push_back(23);

		mesh.init(core, vertices, indices);
		texM->loadCube(core, "sky", facefiles);
		shaders->load(core, "Cube", "Resources/Shaders/VSSky.txt", "Resources/Shaders/PSSky.txt");
		psos->createSkyPSO(core, "SkyPSO", shaders->find("Cube")->vs, shaders->find("Cube")->ps, VertexLayoutCache::getSkyLayout());
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, Matrix& vp) {
		Matrix W;
		W = Matrix::scaling(Vec3(500, 500, 500));
		core->beginRenderPass();
		shaders->updateConstantVS("Cube", "staticMeshBuffer", "VP", &vp);
		shaders->updateConstantVS("Cube", "staticMeshBuffer", "W", &W);
		shaders->updateTexturePS(core, "Cube", "skyMap", texM->getIndex("sky"));
		shaders->apply(core, "Cube");
		psos->bind(core, "SkyPSO");
		mesh.draw(core);
	}
};

class sphere {
public:
	meshBase mesh;

	STATIC_VERTEX addVertex(Vec3 p, Vec3 n, float tu, float tv) {
		STATIC_VERTEX v;
		v.pos = p;
		//v.normal = n;
		v.normal = -p.normalize();
		v.tangent = Vec3(0, 0, 0);
		v.tu = tu;
		v.tv = tv;
		return v;
	}

	void init(Core* core, PSOManager* psos, Shaders* shaders, int rings, int segments, float radius, TextureManager* texM, std::string filename) {
		std::vector<STATIC_VERTEX> vertices;
		for (int lat = 0; lat <= rings; lat++) {
			float theta = lat * M_PI / rings;
			float sinTheta = sinf(theta);
			float cosTheta = cosf(theta);
			for (int lon = 0; lon <= segments; lon++) {
				float phi = lon * 2.0f * M_PI / segments;
				float sinPhi = sinf(phi);
				float cosPhi = cosf(phi);
				Vec3 position(radius * sinTheta * cosPhi, radius * cosTheta, radius * sinTheta * sinPhi);
				Vec3 normal = position.normalize();
				float tu = 1.0f - (float)lon / segments;
				float tv = 1.0f - (float)lat / rings;
				vertices.push_back(addVertex(position, normal, tu, tv));
			}
		}

		std::vector<unsigned int> indices;
		for (int lat = 0; lat < rings; lat++)
		{
			for (int lon = 0; lon < segments; lon++)
			{
				int current = lat * (segments + 1) + lon;
				int next = current + segments + 1;
				indices.push_back(current);
				indices.push_back(next);
				indices.push_back(current + 1);
				indices.push_back(current + 1);
				indices.push_back(next);
				indices.push_back(next + 1);
			}
		}

		mesh.init(core, vertices, indices);
		texM->load(core, "sky", filename);
		shaders->load(core, "sphere", "Resources/Shaders/VS.txt", "Resources/Shaders/PSTextures.txt");
		psos->createPSO(core, "spherePSO", shaders->find("sphere")->vs, shaders->find("sphere")->ps, VertexLayoutCache::getStaticLayout());
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, Matrix& vp) {
		Matrix world;
		world.scaling(Vec3(500.0f, 500.0f, 500.0f));
		core->beginRenderPass();

		shaders->updateConstantVS("sphere", "staticMeshBuffer", "VP", &vp);
		shaders->updateConstantVS("sphere", "staticMeshBuffer", "W", &world);
		shaders->updateTexturePS(core, "sphere", "texsphere", texM->getIndex("sky"));
		shaders->apply(core, "sphere");
		psos->bind(core, "spherePSO");
		mesh.draw(core);
	}
};

class staticModel {
public:
	//create instance of static mesh
	StaticMesh mesh;

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, std::string filename) {
		//initialise with filename of 3D mesh
		mesh.init(core, filename, texM);
		//load in regular vertex shader for static meshes with pixel shader for textures
		shaders->load(core, "staticModel", "Resources/Shaders/VS.txt", "Resources/Shaders/PSTextures.txt");
		//set state for static model 
		psos->createPSO(core, "staticModelPSO", shaders->find("staticModel")->vs, shaders->find("staticModel")->ps, VertexLayoutCache::getStaticLayout());
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, Matrix& vp, Matrix& w) {
		psos->bind(core, "staticModelPSO");
		shaders->updateConstantVS("staticModel", "staticMeshBuffer", "VP", &vp);
		shaders->updateConstantVS("staticModel", "staticMeshBuffer", "W", &w);
		for (int i = 0; i < mesh.meshes.size(); i++) {
			//for all meshes stored in the meshBase vector of static mesh - update their textures 
			shaders->updateTexturePS(core, "staticModel", "texStatic", texM->getIndex(mesh.texFiles[i]));
		}
		shaders->apply(core, "staticModel");
		mesh.draw(core);
	}
};

class staticInstancedModel {
public:
	StaticInstanceMesh mesh;

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, std::string filename, UINT numInstances, float xCoors[], float zCoors[], bool otherwall, bool outertree) {
		mesh.init(core, filename, texM, numInstances, xCoors, zCoors, otherwall, outertree);
		shaders->load(core, "instancedModel", "Resources/Shaders/VSInstances.txt", "Resources/Shaders/PSTextures.txt");
		psos->createPSO(core, "instancedModelPSO", shaders->find("instancedModel")->vs, shaders->find("instancedModel")->ps, VertexLayoutCache::getStaticInstancedLayout());
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, Matrix& vp, UINT numInstances) {
		psos->bind(core, "instancedModelPSO");
		shaders->updateConstantVS("instancedModel", "staticMeshBuffer", "VP", &vp);
		for (int i = 0; i < mesh.meshes.size(); i++) {
			shaders->updateTexturePS(core, "instancedModel", "texInstancedStatic", texM->getIndex(mesh.texFiles[i]));
		}
		shaders->apply(core, "instancedModel");
		mesh.draw(core, numInstances);
	}
};

class animatedModel {
public:
	AnimatedMesh mesh;

	void init(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, std::string filename) {
		mesh.init(core, filename, texM);
		shaders->load(core, "animatedModel", "Resources/Shaders/VSAnimated.txt", "Resources/Shaders/PSTextures.txt");
		psos->createPSO(core, "animatedModelPSO", shaders->find("animatedModel")->vs, shaders->find("animatedModel")->ps, VertexLayoutCache::getAnimatedLayout());
	}

	void update(Shaders* shaders, Matrix& w) {
		shaders->updateConstantVS("animatedModel", "staticMeshBuffer", "W", &w);
	}

	void draw(Core* core, PSOManager* psos, Shaders* shaders, TextureManager* texM, AnimationInstance* instance, Matrix& vp, Matrix& w) {
		psos->bind(core, "animatedModelPSO");
		shaders->updateConstantVS("animatedModel", "staticMeshBuffer", "W", &w);
		shaders->updateConstantVS("animatedModel", "staticMeshBuffer", "VP", &vp);
		shaders->updateConstantVS("animatedModel", "staticMeshBuffer", "bones", instance->matrices);
		for (int i = 0; i < mesh.meshes.size(); i++) {
			shaders->updateTexturePS(core, "animatedModel", "tex", texM->getIndex(mesh.texFiles[i]));
		}
		shaders->apply(core, "animatedModel");
		mesh.draw(core);
	}
};