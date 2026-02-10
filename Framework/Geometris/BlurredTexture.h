#pragma once

#include "TextureRect.h"

class BlurBuffer : public ShaderBuffer
{
public:
	BlurBuffer() :ShaderBuffer(&data, sizeof(Struct))
	{
		data.blurCount = 1;
		data.textureSize = Vector3(0, 0, 1);
		data.blurredSize = Vector2(1, 1);
		data.blurredUV = Vector2(0, 0);
	}

	int* GetBlurCountPointer() { return &data.blurCount; }
	void SetTextureSize(Vector3 size) { data.textureSize = size; }

	struct Struct
	{
		int blurCount;
		Vector3 textureSize;
		//16
		Vector2 blurredSize;
		Vector2 blurredUV;
		//16
	};
private:
	Struct data;
};

class BlurredTexture : public TextureRect
{
public:
	BlurredTexture(Vector3 position, Vector3 size);
	~BlurredTexture();

	void Render();
	void GUI();

private:
	//Texture2D* texture = nullptr;
	BlurBuffer* bb = nullptr;
};