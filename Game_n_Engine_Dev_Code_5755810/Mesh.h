#pragma once

#include <d3d12.h>
#include <vector>

#include "Core.h"
#include "Math.h"

#include "GEMLoader.h"
#include "Textures.h"

//for static models
struct STATIC_VERTEX {
	Vec3 pos;
	Vec3 normal;
	Vec3 tangent;
	float tu;
	float tv;
};

//for sky box cube
struct SKY_VERTEX {
	Vec3 pos;
};

//for animated models
struct ANIMATED_VERTEX {
	Vec3 pos;
	Vec3 normal;
	Vec3 tangent;
	float tu;
	float tv;
	unsigned int bonesIDs[4];
	float boneWeights[4];
};

//for instancing static models 
struct INSTANCE {
	Matrix w;
};


class VertexLayoutCache {
public:
	//layout for static SOLO mesh
	static const D3D12_INPUT_LAYOUT_DESC& getStaticLayout() {
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutStatic[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStatic, 4 };
		return desc;
	}
	//layout for static INSTANCED mesh
	static const D3D12_INPUT_LAYOUT_DESC& getStaticInstancedLayout() {
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutStaticInstanced[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "WORLD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1 },
		{ "WORLD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1 },
		{ "WORLD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1 },
		{ "WORLD", 3, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 48, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStaticInstanced, 8 };
		return desc;
	}
	//layout for animated mesh
	static const D3D12_INPUT_LAYOUT_DESC& getAnimatedLayout() {
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutAnimated[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "BONEIDS", 0, DXGI_FORMAT_R32G32B32A32_UINT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		{ "BONEWEIGHTS", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutAnimated, 6 };
		return desc;
	}

	//layout for sky box cube
	static const D3D12_INPUT_LAYOUT_DESC& getSkyLayout() {
		static const D3D12_INPUT_ELEMENT_DESC skyLayout[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
		};

		static const D3D12_INPUT_LAYOUT_DESC desc = { skyLayout, 1 };
		return desc;
	}
};

class meshBase {
public:
	ID3D12Resource* vertexBuffer;
	ID3D12Resource* indexBuffer;
	ID3D12Resource* instanceBuffer;

	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INDEX_BUFFER_VIEW ibView;
	D3D12_VERTEX_BUFFER_VIEW instanceView;
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;

	D3D12_HEAP_PROPERTIES heapprops;

	unsigned int numMeshIndices;

	~meshBase() { clean(); }

	void init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices, unsigned int* indices, int numIndices) {
		memset(&heapprops, 0, sizeof(D3D12_HEAP_PROPERTIES));
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;

		//create vertex buffer on the heap
		D3D12_RESOURCE_DESC vbDesc;
		memset(&vbDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		vbDesc.Width = numVertices * vertexSizeInBytes;
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		//allocate memory 
		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc, D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&vertexBuffer));
		//copy vertices using helper function
		core->uploadResource(vertexBuffer, vertices, numVertices * vertexSizeInBytes, D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		//fill in view in helper function
		vbView.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
		vbView.StrideInBytes = vertexSizeInBytes;
		vbView.SizeInBytes = numVertices * vertexSizeInBytes;

		//create index buffer on the heap 
		D3D12_RESOURCE_DESC ibDesc;
		memset(&ibDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		ibDesc.Width = numIndices * sizeof(unsigned int);
		ibDesc.Height = 1;
		ibDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		ibDesc.DepthOrArraySize = 1;
		ibDesc.MipLevels = 1;
		ibDesc.SampleDesc.Count = 1;
		ibDesc.SampleDesc.Quality = 0;
		ibDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		//allocate memory 
		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &ibDesc, D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&indexBuffer));
		//copy indices using helper function
		core->uploadResource(indexBuffer, indices, numIndices * sizeof(unsigned int), D3D12_RESOURCE_STATE_INDEX_BUFFER);

		//fill in view in helper function 
		ibView.BufferLocation = indexBuffer->GetGPUVirtualAddress();
		ibView.Format = DXGI_FORMAT_R32_UINT;
		ibView.SizeInBytes = numIndices * sizeof(unsigned int);

		numMeshIndices = numIndices;
	}

	//init for static SOLO meshes
	void init(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector<unsigned int> indices) {
		init(core, &vertices[0], sizeof(STATIC_VERTEX), vertices.size(), &indices[0], indices.size());
		inputLayoutDesc = VertexLayoutCache::getStaticLayout();
	}

	//init for animated meshes
	void init(Core* core, std::vector<ANIMATED_VERTEX> vertices, std::vector<unsigned int> indices) {
		init(core, &vertices[0], sizeof(ANIMATED_VERTEX), vertices.size(), &indices[0], indices.size());
		inputLayoutDesc = VertexLayoutCache::getAnimatedLayout();
	}

	//init for sky box cube
	void init(Core* core, std::vector<SKY_VERTEX> vertices, std::vector<unsigned int> indices) {
		init(core, &vertices[0], sizeof(SKY_VERTEX), vertices.size(), &indices[0], indices.size());
		inputLayoutDesc = VertexLayoutCache::getSkyLayout();
	}

	//init for static INSTANCED meshes
	void init(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector<unsigned int> indices, std::vector<INSTANCE> instances) {
		//normal init for vertex/index buffers
		init(core, vertices.data(), sizeof(STATIC_VERTEX), vertices.size(), indices.data(), indices.size());

		//create instance buffer on heap
		D3D12_RESOURCE_DESC inbDesc = {};
		memset(&inbDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		inbDesc.Width = instances.size() * sizeof(INSTANCE);
		inbDesc.Height = 1;
		inbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		inbDesc.DepthOrArraySize = 1;
		inbDesc.MipLevels = 1;
		inbDesc.SampleDesc.Count = 1;
		inbDesc.SampleDesc.Quality = 0;
		inbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		inbDesc.Alignment = 0; //previously commented
		inbDesc.Format = DXGI_FORMAT_UNKNOWN;
		inbDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

		//allocate memory 
		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &inbDesc, D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&instanceBuffer));
		core->uploadResource(instanceBuffer, instances.data(), instances.size() * sizeof(INSTANCE), D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		instanceView.BufferLocation = instanceBuffer->GetGPUVirtualAddress();
		instanceView.StrideInBytes = sizeof(INSTANCE);
		instanceView.SizeInBytes = instances.size() * sizeof(INSTANCE);

		//set correct input layout
		inputLayoutDesc = VertexLayoutCache::getStaticInstancedLayout();
	}

	//draw for solo meshes
	void draw(Core* core) {
		core->getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->getCommandList()->IASetVertexBuffers(0, 1, &vbView);
		core->getCommandList()->IASetIndexBuffer(&ibView);
		core->getCommandList()->DrawIndexedInstanced(numMeshIndices, 1, 0, 0, 0);
	}

	//draw for instanced meshes 
	void drawInstances(Core* core, UINT numInstances) {
		D3D12_VERTEX_BUFFER_VIEW bufferViews[2] = { vbView, instanceView };

		core->getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->getCommandList()->IASetVertexBuffers(0, 2, bufferViews);
		core->getCommandList()->IASetIndexBuffer(&ibView);
		core->getCommandList()->DrawIndexedInstanced(numMeshIndices, numInstances, 0, 0, 0);
	}

	void clean() {
		if (indexBuffer) { indexBuffer->Release(); }
		if (vertexBuffer) { vertexBuffer->Release(); }
		if (instanceBuffer) { instanceBuffer->Release(); }
	}
};


class StaticMesh {
public:
	//create vector to store mesh and texture info
	std::vector<meshBase*> meshes;
	std::vector<std::string> texFiles;

	void init(Core* core, std::string filename, TextureManager* texM) {
		GEMLoader::GEMModelLoader loader;
		std::vector<GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);

		for (int i = 0; i < gemmeshes.size(); i++) {
			meshBase* mesh = new meshBase();
			std::vector<STATIC_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++) {
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}

			//get file path string from model
			std::string origin = gemmeshes[i].material.find("albedo").getValue();

			//find filename within that string (ie. after last slash)
			size_t slash = origin.find_last_of("\\/");
			std::string filename = (slash == std::string::npos) ? origin : origin.substr(slash + 1);

			//set new path
			std::string filePath = "Resources/Models/Textures/" + filename;

			//load texture using new path
			texM->load(core, origin, filePath);
			texFiles.push_back(origin);

			//initilise using mesh base 
			mesh->init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}
	}

	void draw(Core* core) {
		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->draw(core);
		}
	}
};

class StaticInstanceMesh {
public:
	std::vector<meshBase*> meshes;
	std::vector<std::string> texFiles;

	void init(Core* core, std::string filename, TextureManager* texM, UINT numInstances, float xCoors[], float zCoors[], bool otherwall, bool outertree) {
		GEMLoader::GEMModelLoader loader;
		std::vector<GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);

		for (int i = 0; i < gemmeshes.size(); i++) {
			meshBase* mesh = new meshBase();
			std::vector<STATIC_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++) {
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			//scale and translate all instances
			std::vector<INSTANCE> instances(numInstances);
			for (int i = 0; i < numInstances; i++) {
				if (otherwall) { //half of my wall instances have a 90 degree rotation on them
					instances[i].w = Matrix::scaling(Vec3(0.01f, 0.01f, 0.01f)) * Matrix::rotY(M_PI / 2.0f) * Matrix::translation(Vec3(xCoors[i], 0, zCoors[i])); //world matrices for each instanced mesh
				}
				else {
					if (outertree) { //taller scale on the outer trees
						instances[i].w = Matrix::scaling(Vec3(0.015f, 0.02f, 0.012f)) * Matrix::translation(Vec3(xCoors[i], 0, zCoors[i]));
					}
					else { //everything else just gets regular scale and no rotation
						instances[i].w = Matrix::scaling(Vec3(0.01f, 0.01f, 0.01f)) * Matrix::translation(Vec3(xCoors[i], 0, zCoors[i]));
					}
				}
			}
			std::string origin = gemmeshes[i].material.find("albedo").getValue();
			size_t slash = origin.find_last_of("\\/");
			std::string filename = (slash == std::string::npos) ? origin : origin.substr(slash + 1);
			std::string filePath = "Resources/Models/Textures/" + filename;
			texM->load(core, origin, filePath);
			texFiles.push_back(origin);

			mesh->init(core, vertices, gemmeshes[i].indices, instances); //add instances to mesh to handle multiple 
			meshes.push_back(mesh);
		}
	}

	void draw(Core* core, UINT numInstances) {
		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->drawInstances(core, numInstances); //call a different draw call to create multiple instances 
		}
	}
};

class tileInstanceMesh {
public:
	std::vector<meshBase*> meshes;
	std::vector<std::string> texFiles;

	STATIC_VERTEX addVertex(Vec3 p, Vec3 n, float tu, float tv) {
		STATIC_VERTEX v;
		v.pos = p;
		v.normal = n;
		v.tangent = Vec3(0, 0, 0);
		v.tu = tu;
		v.tv = tv;
		return v;
	}

	void init(Core* core, std::string filename, TextureManager* texM, UINT numInstances, float xCoors[], float zCoors[], std::string texName) {
		meshBase* mesh = new meshBase();

		std::vector<STATIC_VERTEX> vertices;
		vertices.push_back(addVertex(Vec3(-5, 0, -5), Vec3(0, 1, 0), 0, 0));
		vertices.push_back(addVertex(Vec3(5, 0, -5), Vec3(0, 1, 0), 1, 0));
		vertices.push_back(addVertex(Vec3(-5, 0, 5), Vec3(0, 1, 0), 0, 1));
		vertices.push_back(addVertex(Vec3(5, 0, 5), Vec3(0, 1, 0), 1, 1));
		std::vector<unsigned int> indices;
		indices.push_back(0);
		indices.push_back(1);
		indices.push_back(2);
		indices.push_back(1);
		indices.push_back(3);
		indices.push_back(2);

		std::vector<INSTANCE> instances(numInstances);
		for (int i = 0; i < numInstances; i++) {
			instances[i].w = Matrix::translation(Vec3(xCoors[i], 0, zCoors[i]));
		}

		mesh->init(core, vertices, indices, instances);
		meshes.push_back(mesh);
		texFiles.push_back(texName);
	}

	void draw(Core* core, UINT numInstances) {
		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->drawInstances(core, numInstances);
		}
	}
};

class AnimatedMesh {
public:
	std::vector<meshBase*> meshes;
	Animation animation;

	std::vector<std::string> texFiles;

	void init(Core* core, std::string filename, TextureManager* texM) {
		GEMLoader::GEMModelLoader loader;
		std::vector<GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemanimation;
		loader.load(filename, gemmeshes, gemanimation);

		for (int i = 0; i < gemmeshes.size(); i++) {
			meshBase* mesh = new meshBase();
			std::vector<ANIMATED_VERTEX> vertices;

			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++) {
				ANIMATED_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(ANIMATED_VERTEX));
				vertices.push_back(v);
			}

			std::string origin = gemmeshes[i].material.find("albedo").getValue();
			size_t slash = origin.find_last_of("\\/");
			std::string filename = (slash == std::string::npos) ? origin : origin.substr(slash + 1);
			std::string filePath = "Resources/Models/Textures/" + filename;
			texM->load(core, origin, filePath);
			texFiles.push_back(origin);

			mesh->init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		memcpy(&animation.skeleton.globalInverse, &gemanimation.globalInverse, 16 * sizeof(float));

		for (int i = 0; i < gemanimation.bones.size(); i++) {
			Bone bone;
			bone.name = gemanimation.bones[i].name;
			memcpy(&bone.offset, &gemanimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemanimation.bones[i].parentIndex;
			animation.skeleton.bones.push_back(bone);
		}

		for (int i = 0; i < gemanimation.animations.size(); i++) {
			std::string name = gemanimation.animations[i].name;
			AnimationSequence aseq;
			aseq.ticksPerSecond = gemanimation.animations[i].ticksPerSecond;

			for (int j = 0; j < gemanimation.animations[i].frames.size(); j++) {
				AnimationFrame frame;

				for (int index = 0; index < gemanimation.animations[i].frames[j].positions.size(); index++) {
					Vec3 p;
					Quaternion q;
					Vec3 s;
					memcpy(&p, &gemanimation.animations[i].frames[j].positions[index], sizeof(Vec3));
					frame.positions.push_back(p);
					memcpy(&q, &gemanimation.animations[i].frames[j].rotations[index], sizeof(Quaternion));
					frame.rotations.push_back(q);
					memcpy(&s, &gemanimation.animations[i].frames[j].scales[index], sizeof(Vec3));
					frame.scales.push_back(s);
				}

				aseq.frames.push_back(frame);
			}

			animation.animations.insert({ name, aseq });
		}
	}

	void draw(Core* core) {
		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->draw(core);
		}
	}
};