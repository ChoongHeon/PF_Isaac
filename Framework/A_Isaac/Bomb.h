#pragma once
#include "Character.h"

class Bomb :public Character
{
public:
	Bomb(Vector3 position, Vector3 size);
	~Bomb();

	void Update(Vector3 position);
	void Render();

	bool GetIsDownE() { return isDownE; }
	void SetIsDownE(bool isDownE) { this->isDownE = isDownE; }
	
	float GetDeltaTime() { return bombDeltaTime; }
	float GetPlayRate() { return bombPlayRate; }

private:
	float bombDeltaTime = 0.0f;
	float bombPlayRate = 2.0f;

	bool isDownE = false;
	Vector3 bombPos = Values::ZeroVector;
};