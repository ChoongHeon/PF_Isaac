#pragma once
#include "Character.h"

class Monsters :public Character
{
public:
	Monsters(Vector3 position, Vector3 size);
	~Monsters();

	void Update();
	void MonstersMove(Vector3 position);
	void MonstersAutoMove();

	void Attack(Vector3 position);

	vector<TearsDatas>& GetTearsDatas() { return tearsDatas; }

private:
	vector<TearsDatas> tearsDatas;

	AnimationClip* monsterTearsClip;

	bool isMoving = false;

	Vector3 AutoMovePos = Values::ZeroVector;

	float AutoMoveDeltaTime = 0.0f;
	float AutoMovePlayTime = 3.0f;
};