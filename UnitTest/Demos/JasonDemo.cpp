#include "stdafx.h"
#include "JasonDemo.h"
#include "Utilities/json.h"

void JasonDemo::Init()
{
	/*Json::Value root;
	Json::Value spriteData;
	string imageName = "tiles.png";
	Json::SetValue(spriteData, "ImageName", imageName);

	Json::Value uvData;
	float u = 1.0f;
	float v = 1.0f;
	Json::SetValue(uvData, "u", u);
	Json::SetValue(uvData, "v", v);

	Json::Value position;
	Vector3 pos = Vector3(10, 20, 30);
	Json::SetValue(position, "pos", pos);

	spriteData["uvData"] = uvData;
	spriteData["position"] = position;

	root["SpriteData"] = spriteData;

	Json::WriteData(L"./test.json", &root);*/

	Json::Value root;
	Json::ReadData(L"./test.json", &root);

	Json::Value SpriteData = root["SpriteData"];
	string imageName;
	Json::GetValue(SpriteData, "ImageName", imageName);

	Json::Value position = SpriteData["position"];
	Vector3 pos;
	Json::GetValue(position, "pos", pos);

	Json::Value uvData = SpriteData["uvData"];
	Vector2 uv;
	//float u, v;
	Json::GetValue(uvData, "u", uv.x);
	Json::GetValue(uvData, "v", uv.y);
	
	int a = 10;

}

void JasonDemo::Destroy()
{
}
