#include "stdafx.h"
#include "TileMapDemo.h"
#include "TileMap/TileMap.h"
#include "TileMap/TileSet.h"

void TileMapDemo::Init()
{
	TileSet::Create();
	//spacing 40으로 할게.
	uint spacing = 40;
	uint width = WinMaxWidth / spacing;
	uint height = WinMaxHeight / spacing;
	tm = new TileMap(width, height, spacing);
	bkImage = new Texture2D(TexturePath + L"Map.png");

}

void TileMapDemo::Destroy()
{
	SAFE_DELETE(bkImage);
	SAFE_DELETE(tm);
	TileSet::Delete();
}

void TileMapDemo::Update()
{
	tm->Update();
}

void TileMapDemo::Render()
{
	tm->Render();
}

void TileMapDemo::GUI()
{
	tm->GUI();
	TileSet::Get()->GUI();
}
