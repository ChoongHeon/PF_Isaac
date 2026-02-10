#pragma once
#include "Character.h"
#include "Monsters.h"

class Player :public Character
{
public:
	Player(Vector3 position, Vector3 size);
	~Player();

	void Update();
	void PlayerMove();

	void Attack();

	void CreateTear(TearsVector way);
	void DeleteTear(int num);
	void DeleteTear() { tearsDatas.clear(); }
	bool GetTearIntersect(int num)
	{
		if (tearsDatas.size() == 0 || tearsDatas.size() < num)
			return true;
		else
			return tearsDatas[num].checkIntersect;
	}
	void SetTearIntersect(int num) { tearsDatas[num].checkIntersect = true; }

	vector<TearsDatas>& GetTearsDatas() { return tearsDatas; }

	bool GetIsAttacked() { return isAttacked; }
	void SetIsAttacked(bool isAttacked) { this->isAttacked = isAttacked; }

	void SetDefaultHp() { hp = 6; }

	Vector3 GetTearsVector(int num)
	{
		Vector3 temp = Values::ZeroVector;
		if (tearsDatas[num].way == UP)
			temp.y = 30;
		else if (tearsDatas[num].way == DOWN)
			temp.y = -30;
		else if (tearsDatas[num].way == LEFT)
			temp.x = -30;
		else if (tearsDatas[num].way == RIGHT)
			temp.x = 30;
		
		return temp;
	}

private:
	vector<TearsDatas> tearsDatas;

	bool isAttacked = false;
};