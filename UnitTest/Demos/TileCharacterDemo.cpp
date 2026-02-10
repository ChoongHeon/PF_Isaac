#include "stdafx.h"
#include "TileCharacterDemo.h"

#include "Game/Player.h"

#include "TileMap/TileMap.h"
#include "TileMap/TileSet.h"

void TileCharacterDemo::Init()
{
	TileSet::Create();
	//spacing 40으로 할게.
	uint spacing = 40;
	uint width = WinMaxWidth / spacing;
	uint height = WinMaxHeight / spacing;
	tm = new TileMap(width, height, spacing);

	player = new Player(Vector3(WinMaxWidth * 0.5f, WinMaxHeight * 0.5f, 0), Vector3(spacing, spacing, 1));
	destination = player->GetPositon();
}

void TileCharacterDemo::Destroy()
{
	SAFE_DELETE(tm);
	TileSet::Delete();
}

void TileCharacterDemo::Update()
{
	player->Update();
	tm->Update();
	PlayerMove();
}

void TileCharacterDemo::Render()
{
	tm->Render();
	player->Render();
}

void TileCharacterDemo::GUI()
{
	tm->GUI();
	TileSet::Get()->GUI();
}

void TileCharacterDemo::PlayerMove()
{
	player->Move();
	/*if (KeyPressUp)
		destination = tm->GetNextTilePos(player->GetCenterPosition(), Vector2(0, 1), bWalkable);
	else if (KeyPressDown)
		destination = tm->GetNextTilePos(player->GetCenterPosition(), Vector2(0, -1), bWalkable);
	else if (KeyPressLeft)
		destination = tm->GetNextTilePos(player->GetCenterPosition(), Vector2(-1, 0), bWalkable);
	else if (KeyPressRight)
		destination = tm->GetNextTilePos(player->GetCenterPosition(), Vector2(1, 0), bWalkable);

	static Vector3 newPos = Values::ZeroVector;
	if (!Math::Approximation(player->GetPositon(), destination, 0.001f) && bWalkable)
	{
		D3DXVec3Lerp(&newPos, &player->GetPositon(), &destination, 10 * Time::Delta());
		player->Move(newPos);
	}*/
}
