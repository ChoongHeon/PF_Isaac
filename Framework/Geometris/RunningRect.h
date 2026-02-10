#pragma once

#include "Rect.h"

class RunningRect : public Rect
{
public:
	RunningRect(D3DXVECTOR3 position, D3DXVECTOR3 size);
	~RunningRect();
	
	void Update();	//상속 안했음.

	void GUI() override;

	void AutoMove();	//장애물이 한 쪽 방향으로 올거라 매개변수 안 받아줄게.
	bool CheckOut(float outPos);
	void Reposition(float xPos);
	float GetPositionX() { return position.x; }

	void Jump();	//점프 감지

	static float speed;
private:
	static UINT objCount;
	UINT index = 0;
	string label = "";

	bool bJump = false;	//space여부
	float vy = 0.0f;	//속력
	float jumpAccel = -600.0f;	//내려오는 속도
	float jumpSpeed = 600.0f;	//첫 점프
	float groundY = 0.0f;	//바닥 감지.
};