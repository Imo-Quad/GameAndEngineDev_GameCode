#pragma once

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "Core.h"

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#pragma comment(lib, "d3d12")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "d3dcompiler.lib")

#include <map>
#include <vector>
#include <string>

//texture class to load one texture
class Texture {
public:
	ID3D12Resource* tex = nullptr;
	int heapOffset = -1;
	DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

	bool cubeTexture = false; //for cube sky box experiment 

	//void release() {
		//if (tex) { tex->Release(); tex = nullptr; }
	//}

	//regular 2d texture upload
	void upload(Core* core, int width, int height, unsigned char* data) {
		D3D12_HEAP_PROPERTIES heapDesc = {};
		heapDesc.Type = D3D12_HEAP_TYPE_DEFAULT;

		D3D12_RESOURCE_DESC textureDesc = {};
		textureDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		textureDesc.Width = width;
		textureDesc.Height = height;
		textureDesc.DepthOrArraySize = 1; //just 1 because its not a 3d texture
		textureDesc.MipLevels = 1;
		textureDesc.Format = format;
		textureDesc.SampleDesc.Count = 1;
		textureDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;

		HRESULT hr = core->device->CreateCommittedResource(&heapDesc, D3D12_HEAP_FLAG_NONE, &textureDesc, D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(&tex));

		if (FAILED(hr)) {
			OutputDebugStringA("CreateCommittedResource failed\n");
			return;
		}

		//copy to upload heap and GPU memory 
		UINT64 size = 0;
		D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint;

		core->device->GetCopyableFootprints(&textureDesc, 0, 1, 0, &footprint, nullptr, nullptr, &size);

		UINT rowPitch = footprint.Footprint.RowPitch;
		unsigned char* uploadData = new unsigned char[rowPitch * height];

		for (UINT y = 0; y < height; y++) {
			memcpy(uploadData + y * rowPitch, data + y * width * 4, width * 4);
		}

		core->uploadResource(tex, uploadData, rowPitch * height, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, &footprint);

		delete[] uploadData;

		//create shader resource view for texture 
		D3D12_CPU_DESCRIPTOR_HANDLE srvHandle = core->srvHeap.getNextCPUHandle();
		D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
		srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		srvDesc.Format = format;
		srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = 1;


		core->device->CreateShaderResourceView(tex, &srvDesc, srvHandle);

		heapOffset = core->srvHeap.used - 1;
	}

	//different upload for 6 face cube texture instead
	void uploadCube(Core* core, int width, int height, unsigned char* faces[6]) { //faces[6] is array of filenames of textures
		cubeTexture = true;

		D3D12_HEAP_PROPERTIES heapDesc = {};
		heapDesc.Type = D3D12_HEAP_TYPE_DEFAULT;

		D3D12_RESOURCE_DESC textureDesc = {};
		textureDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		textureDesc.Width = width;
		textureDesc.Height = height;
		textureDesc.DepthOrArraySize = 6; //6 for 6 faces
		textureDesc.MipLevels = 1;
		textureDesc.Format = format;
		textureDesc.SampleDesc.Count = 1;
		textureDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;

		textureDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

		HRESULT hr = core->device->CreateCommittedResource(&heapDesc, D3D12_HEAP_FLAG_NONE, &textureDesc, D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(&tex));

		if (FAILED(hr)) {
			OutputDebugStringA("CreateCommittedResource failed\n");
			return;
		}

		D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprints[6];
		UINT64 rowSizesInBytes[6];
		UINT64 totalBytes = 0;

		core->device->GetCopyableFootprints(&textureDesc, 0, 6, 0, footprints, nullptr, rowSizesInBytes, &totalBytes);

		for (int i = 0; i < 6; i++) { //not sure what to put here - this code isn't working 
			//core->uploadResourceCube(tex, faces[i], rowSizesInBytes[i] * height, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, &footprints[i], i);
		}

		//create shader resource view for cube
		D3D12_CPU_DESCRIPTOR_HANDLE srvHandle = core->srvHeap.getNextCPUHandle();
		D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
		srvDesc.Format = format;
		srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURECUBE;
		srvDesc.TextureCube.MostDetailedMip = 0;
		srvDesc.TextureCube.MipLevels = 1;
		srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;

		core->device->CreateShaderResourceView(tex, &srvDesc, srvHandle);

		heapOffset = core->srvHeap.used - 1;
	}

	void load(Core* core, std::string filename) {
		int w = 0;
		int h = 0;
		int channels = 0;
		unsigned char* texels = stbi_load(filename.c_str(), &w, &h, &channels, 0);

		//check if failed to load 
		if (!texels) {
			printf("Failed to load texture: %s\n", filename.c_str());
			return;
		}

		if (channels == 3) {
			unsigned char* texelsWithAlpha = new unsigned char[w * h * 4];

			for (int i = 0; i < w * h; i++) {
				texelsWithAlpha[i * 4 + 0] = texels[i * 3 + 0];
				texelsWithAlpha[i * 4 + 1] = texels[i * 3 + 1];
				texelsWithAlpha[i * 4 + 2] = texels[i * 3 + 2];
				texelsWithAlpha[i * 4 + 3] = 255;
			}
			upload(core, w, h, texelsWithAlpha); //upload with added alpha if previously without
			delete[] texelsWithAlpha;
		}
		else {
			upload(core, w, h, texels); //else upload as is because texture already had 4 channels (including alpha)
		}
		stbi_image_free(texels);
	}
};

//texture manager to make sure each texture is only loaded once/ not taking up unneeded data
class TextureManager {
public:
	std::map<std::string, Texture*> texs;

	//loads a texture ONLY once
	Texture* load(Core* core, const std::string name, const std::string filename) {
		if (texs.find(name) != texs.end()) { //if not equal then the texture is found 
			return texs[name]; //return because it does not need to be loaded again
		}

		//otherwise, create new texture and load it based on filename 
		Texture* tex = new Texture();
		tex->load(core, filename);

		texs[name] = tex;
		return tex;
	}

	//loads a 6 face cube texture instead
	Texture* loadCube(Core* core, const std::string& name, const std::string faces[6]) {
		//check if already loaded 
		if (texs.find(name) != texs.end()) {
			return texs[name];
		}

		//otherwise create new texture
		Texture* tex = new Texture();
		unsigned char* faceTexels[6] = {};

		//load texture 
		int w = 0;
		int h = 0;
		int channels = 0;
		for (int i = 0; i < 6; ++i) { //loop 6 times for each face
			unsigned char* texels = stbi_load(faces[i].c_str(), &w, &h, &channels, 4);

			//check failed to load 
			if (!texels) {
				printf("Failed to load face: %s\n", faces[i].c_str());
				return nullptr;
			}

			faceTexels[i] = texels;
		}

		//send to different upload for cube specific
		tex->uploadCube(core, w, h, faceTexels);

		for (int i = 0; i < 6; i++) {
			stbi_image_free(faceTexels[i]);
		}

		texs[name] = tex;
		return tex;
	}

	//find texture index for shader binding
	int getIndex(const std::string& name) {
		if (texs.find(name) == texs.end()) {
			return -1;
		}
		return texs.find(name)->second->heapOffset;
	}
};