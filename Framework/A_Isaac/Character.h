#pragma once
#include "Geometris/AnimationRect.h"
#include "Utilities/Animator.h"

enum TearsVector
{
	AUTO = 0,
	UP,
	DOWN,
	LEFT,
	RIGHT
};

struct TearsDatas
{
	AnimationRect* tearsRect = nullptr;
	Animator* tearsAni = nullptr;
	TearsVector way;
	Vector3 endPos = Values::ZeroVector;
	bool checkIntersect = false;
};

class Character
{
public:
	Character(Vector3 position, Vector3 size);
	virtual ~Character();

	void Update();
	void Render();

	virtual void GUI();
	Vector3 GetCenterPosition() { return animRect->GetCenterPosition(); }
	Vector3 GetPositon() { return animRect->GetPosition(); }
	void SetPosition(Vector3 position) { animRect->SetPosition(position); }
	void SetPosNextRoom() { animRect->SetPosition(Vector3(1, WinMaxHeight / 2, 0)); }
	void SetPosPrevRoom() { animRect->SetPosition(Vector3(WinMaxWidth - 1, WinMaxHeight / 2, 0)); }
	void Move(Vector3 destination) { animRect->Move(destination); }
	void Move() { animRect->Move(); }
	TransformData* GetTransformData() { return animRect->GetTransformData(); }

	RectEdge GetRectEdge() { return animRect->GetRectEdge(); }

	bool GetIsAttacked() { return isAttacked; }
	void SetIsAttacked(bool b) { isAttacked = b; }
	int GetHp() { return hp; }
	void AddHp(int hp)
	{
		this->hp += hp;
		if (this->hp < 0)
			this->hp = 0;
	}

protected:
	Vector3 position;
	Vector3 size;

	AnimationRect* animRect = nullptr;
	Animator* animator = nullptr;
	unordered_map<string, Texture2D*> textureMap;

	AnimationClip* TearsClip = nullptr;

	bool isAttacked = false;
	int hp = 3;

	float deltaTime = 0.0f;
	float playRate = 1.0f / 3.0f;
	float AttackedDeltaTime = 0.0f;
	float AttackedRate = 2.0f;
};