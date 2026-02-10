#pragma once

class IsaacDemo : public IObject
{
public:
	void Init() override;
	void Destroy() override;

	void Update() override;

	void PreRender() override {};
	void Render() override;
	void PostRender() override {};

	void GUI() override;

	void Move();

	void CheckAttacked();
	void CheckBomb();

	void Restart();

private:
	class Player* player = nullptr;
	vector<class Monsters*> monsters;
	class Bomb* bomb = nullptr;
	class TextureRect* bgImage = nullptr;
	vector<TextureRect*> rocks;

	uint spacing = 80;
	uint width;
	uint height;
	
	uint roomNum = 0;
	uint MaxRoomNum = 10;

	float deltaTime = 0.0f;
	float playRate = 2.0f;

	bool CheckClear = false;

	bool CheckDead = false;

	bool isUIOpen = false;
};