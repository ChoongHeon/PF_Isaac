#include "stdafx.h"
#include "IsaacDemo.h"

#include "A_Isaac/Player.h"
#include "A_Isaac/Monsters.h"
#include "A_Isaac/Bomb.h"

#include "Geometris/TextureRect.h"
#include "Geometris/AnimationRect.h"
#include "Utilities/Animator.h"

#include "TileMap/TileMap.h"
#include "TileMap/TileSet.h"

#include "Geometris/BoundingBox/OBB.h"

void IsaacDemo::Init()
{
	bgImage = new TextureRect(Vector3(0, 0, 0), Vector3(WinMaxWidth, WinMaxHeight, 1), 0);
	bgImage->SetSRV(TexturePath + L"StageDefault.png");

	width = WinMaxWidth / spacing;
	height = WinMaxHeight / spacing;
	
	player = new Player(Vector3(WinMaxWidth * 0.5f - spacing * 0.5f, WinMaxHeight * 0.5f - spacing * 0.5f, 0), Vector3(spacing, spacing, 1));

	bomb = new Bomb(Vector3(WinMaxWidth, WinMaxHeight, 0), Vector3(spacing, spacing, 1));
}

void IsaacDemo::Destroy()
{
	SAFE_DELETE(bomb);
	for (Monsters* monster : monsters)
		SAFE_DELETE(monster);
	SAFE_DELETE(player);
	for (TextureRect* rock : rocks)
		SAFE_DELETE(rock);
	SAFE_DELETE(bgImage)
}

void IsaacDemo::Update()
{
	Move();

	for (TextureRect* rock : rocks)
		rock->Update();

	player->Update();
	
	bomb->Update(player->GetPositon());

	if ((roomNum == MaxRoomNum || monsters.size() != 0) && player->GetPositon().x > WinMaxWidth - spacing)
	{
		Vector3 tempPos = player->GetPositon();
		tempPos.x = WinMaxWidth - spacing;
		player->SetPosition(tempPos);
	}

	if (roomNum != MaxRoomNum && player->GetPositon().x >= WinMaxWidth && monsters.size() == 0)
	{
		roomNum++;
		if (player->GetHp() < 6)
			player->AddHp(1);	//플레이어 HP 회복
		player->SetPosNextRoom();	//플레이어 위치 초기화
		player->DeleteTear();	//피사체 초기화
		bomb->SetIsDownE(false);	//폭탄 초기화

		/////// 구조물 초기화 {
		rocks.clear();
		int tempX, tempY;
		for (int i = 0; i < 8; i++)
		{
			tempX = (rand() % (WinMaxWidth / spacing - 2) + 1) * spacing;
			tempY = (rand() % (WinMaxHeight / spacing - 2) + 1) * spacing;

			rocks.push_back(new TextureRect(Vector3(tempX, tempY, 0), Vector3(spacing, spacing, 1), 0));
			rocks.back()->SetSRV(TexturePath + L"rock.png");
		}
		/////// } 구조물 초기화
		
		/////// 몬스터 초기화 {
		monsters.clear();
		int monstersCount = rand() % 4 + 1;
		if (roomNum == MaxRoomNum)
			monstersCount = 8;	//마지막 방이라면 몬스터 수 8마리

		for (int i = 0; i < monstersCount; i++)
		{
			int tempPosX = rand() % 1080 + 100;
			int tempPosY = rand() % 520 + 100;
			monsters.push_back(new Monsters(Vector3(tempPosX, tempPosY, 0), Vector3(spacing, spacing, 1)));
		}
		/////// } 몬스터 초기화
	}

	for (Monsters* monster : monsters)
		monster->MonstersMove(player->GetPositon());
		
	for (Monsters* monster : monsters)
		monster->Update();

	CheckAttacked();
	
	CheckBomb();

	if ((roomNum == MaxRoomNum && monsters.size() == 0))
		CheckClear = true;
	else
		CheckClear = false;

	if (player->GetHp() <= 0)
	{
		Restart();
		CheckDead = true;
	}

	static float deadDelta = 0.0f;
	static float deadPlayRate = 3.0f;
	if (CheckDead)
	{
		if (deadDelta > deadPlayRate)
		{
			CheckDead = false;
			deadDelta = 0.0f;
		}
		else
			deadDelta += Time::Delta();
	}
}

void IsaacDemo::Render()
{
	bgImage->Render();
	for (TextureRect* rock : rocks)
		rock->Render();
	
	bomb->Render();

	for (Monsters* monster : monsters)
		monster->Render();

	player->Render();

	player->Attack();
	for (Monsters* monster : monsters)
		monster->Attack(player->GetCenterPosition());


}

void IsaacDemo::GUI()
{
	//ImGui::ShowDemoWindow();

	static bool bOpen = true;


	

	if (isUIOpen)
	{
		if (KeyDown('U'))
			isUIOpen = false;

		ImGui::SetNextWindowPos({ 1, 1 });
		ImGui::Begin("Restart"
			, &bOpen
			, ImGuiWindowFlags_NoBackground
			| ImGuiWindowFlags_NoTitleBar
			| ImGuiWindowFlags_NoResize
			| ImGuiWindowFlags_NoMove
		);
		{
			if (ImGui::Button("Restart"))
				Restart();

		}
		ImGui::End();
	}
	else if (!isUIOpen)
	{
		if (KeyDown('U'))
			isUIOpen = true;
	}

	if (!CheckClear && !CheckDead)
	{
		ImGui::SetNextWindowPos({ player->GetPositon().x + 10, WinMaxHeight - (player->GetPositon().y + spacing * 1.5f) });
		ImGui::Begin("HP"
			, &bOpen
			, ImGuiWindowFlags_NoBackground
			| ImGuiWindowFlags_NoTitleBar
			| ImGuiWindowFlags_NoResize
			| ImGuiWindowFlags_NoMove
		);
		{
			string hp = "HP : " + to_string(player->GetHp());
			ImGui::TextColored(ImVec4(1, 0, 0, 1), hp.c_str());
		}
		ImGui::End();
	}
	else if(CheckClear)
	{
		ImGui::SetNextWindowPos({ player->GetPositon().x - 10, WinMaxHeight - (player->GetPositon().y + spacing * 1.5f) });
		ImGui::Begin("Clear"
			, &bOpen
			, ImGuiWindowFlags_NoBackground
			| ImGuiWindowFlags_NoTitleBar
			| ImGuiWindowFlags_NoResize
			| ImGuiWindowFlags_NoMove
		);
		{
			string clear = "Game Clear!!";
			ImGui::TextColored(ImVec4(1, 1, 1, 1), clear.c_str());
		}
		ImGui::End();
	}
	else if (CheckDead)
	{
		ImGui::SetNextWindowPos({ player->GetPositon().x, WinMaxHeight - (player->GetPositon().y + spacing * 1.5f) });
		ImGui::Begin("Dead"
			, &bOpen
			, ImGuiWindowFlags_NoBackground
			| ImGuiWindowFlags_NoTitleBar
			| ImGuiWindowFlags_NoResize
			| ImGuiWindowFlags_NoMove
		);
		{
			string dead = "You Die!!";
			ImGui::TextColored(ImVec4(1, 1, 1, 1), dead.c_str());
		}
		ImGui::End();
	}
}

void IsaacDemo::Move()
{
	RectEdge pRE, rRE;

	for (TextureRect* rock : rocks)
	{
		pRE = player->GetRectEdge();
		rRE = rock->GetRectEdge();

		if ((rRE.LT.y >= pRE.LT.y - spacing * 0.75f && pRE.LT.y - spacing * 0.75f >= rRE.RB.y) || (rRE.LT.y >= pRE.RB.y && pRE.RB.y >= rRE.RB.y))
		{
			if (pRE.RB.x > rRE.RB.x && pRE.LT.x <= rRE.RB.x)	//Right → Left Intersect (player → rock)
				player->SetPosition(Vector3(rock->GetPosition().x + spacing, player->GetPositon().y, 0));
			else if (pRE.LT.x < rRE.LT.x && pRE.RB.x >= rRE.LT.x)	//Left → Right
				player->SetPosition(Vector3(rock->GetPosition().x - spacing, player->GetPositon().y, 0));
		}
		else if ((rRE.LT.x < pRE.LT.x + spacing * 0.25f && pRE.LT.x + spacing * 0.25f < rRE.RB.x) || (rRE.LT.x < pRE.RB.x - spacing * 0.25f && pRE.RB.x - spacing * 0.25f < rRE.RB.x))
		{
			if (pRE.RB.y < rRE.RB.y && pRE.LT.y - spacing / 2 >= rRE.RB.y - 5)	//Down → Up
				player->SetPosition(Vector3(player->GetPositon().x, rock->GetPosition().y - spacing / 2 - 5, 0));
			else if (pRE.LT.y > rRE.LT.y && pRE.RB.y <= rRE.LT.y + 5)	//Up → Down
				player->SetPosition(Vector3(player->GetPositon().x, rock->GetPosition().y + spacing + 5, 0));
		}
	}

	for (Monsters* monster : monsters)
	{
		for(TextureRect* rock : rocks)
		{
			pRE = monster->GetRectEdge();
			rRE = rock->GetRectEdge();

			if ((rRE.LT.y >= pRE.LT.y - spacing * 0.75f && pRE.LT.y - spacing * 0.75f >= rRE.RB.y) || (rRE.LT.y >= pRE.RB.y && pRE.RB.y >= rRE.RB.y))
			{
				if (pRE.RB.x > rRE.RB.x && pRE.LT.x <= rRE.RB.x)	//Right → Left Intersect (monster → rock)
					monster->SetPosition(Vector3(rock->GetPosition().x + spacing, monster->GetPositon().y, 0));
				else if (pRE.LT.x < rRE.LT.x && pRE.RB.x >= rRE.LT.x)	//Left → Right
					monster->SetPosition(Vector3(rock->GetPosition().x - spacing, monster->GetPositon().y, 0));
			}
			else if ((rRE.LT.x < pRE.LT.x + spacing * 0.25f && pRE.LT.x + spacing * 0.25f < rRE.RB.x) || (rRE.LT.x < pRE.RB.x - spacing * 0.25f && pRE.RB.x - spacing * 0.25f < rRE.RB.x))
			{
				if (pRE.RB.y < rRE.RB.y && pRE.LT.y - spacing / 2 >= rRE.RB.y - 5)	//Down → Up
					monster->SetPosition(Vector3(monster->GetPositon().x, rock->GetPosition().y - spacing / 2 - 5, 0));
				else if (pRE.LT.y > rRE.LT.y && pRE.RB.y <= rRE.LT.y + 5)	//Up → Down
					monster->SetPosition(Vector3(monster->GetPositon().x, rock->GetPosition().y + spacing + 5, 0));
			}
		}
	}

}

void IsaacDemo::CheckAttacked()
{
	if (monsters.size() == 0)
		return;

	if (monsters.size() > 0)
	{
		vector<Monsters*>::iterator iter = monsters.begin();
		for (Monsters* monster : monsters)
		{
			if (monster->GetHp() <= 0)
			{
				iter = monsters.erase(iter);
				if (iter != monsters.begin())
					iter = prev(iter);
			}
			if (monsters.size() > 0 && iter != monsters.end() - 1)
				iter++;
		}
	}

	OBB* pObb = new OBB(player->GetTransformData());	//player obb data
	pObb->Calculation();
	vector<OBB*> mObbs;	//monsters obb datas
	for (Monsters* monster : monsters)	//monsters obb datas 
	{
		mObbs.push_back(new OBB(monster->GetTransformData()));
		mObbs.back()->Calculation();
	}

	vector<TearsDatas> pTears = player->GetTearsDatas();
	if (pTears.size() != 0)
	{
		vector<OBB*> pTearsObbs;
		for (TearsDatas pTear : pTears)
		{
			pTearsObbs.push_back(new OBB(pTear.tearsRect->GetTransformData()));
			pTearsObbs.back()->Calculation();
		}

		for (int i = 0; i < pTearsObbs.size(); i++)
		{
			for (int j = 0; j < mObbs.size(); j++)
			{
				if (OBB::CheckIntersect(mObbs[j], pTearsObbs[i]))
				{
					if(!player->GetTearIntersect(i))
					{
						player->SetTearIntersect(i);
						monsters[j]->SetPosition(monsters[j]->GetPositon() + player->GetTearsVector(i));
						player->DeleteTear(i);
						monsters[j]->AddHp(-1);
						monsters[j]->SetIsAttacked(true);
					}
				}
			}
		}
	}//if (pTears.size() != 0)

	for (int i = 0; i < mObbs.size(); i++)
	{
		if (OBB::CheckIntersect(mObbs[i], pObb))
		{
			if (!player->GetIsAttacked())
			{
				player->AddHp(-1);
				player->SetIsAttacked(true);
			}
		}
	}
}

void IsaacDemo::CheckBomb()
{
	if (!bomb->GetIsDownE())
		return;

	Vector3 bombPos = bomb->GetCenterPosition();

	{//bomb → rock	
		if (rocks.size() > 0)
		{
			vector<TextureRect*>::iterator iter = rocks.begin();
			for (TextureRect* rock : rocks)
			{
				/*if (bomb->GetDeltaTime() >= bomb->GetPlayRate() &&
					bombPos.x - spacing * 1.5f <= rock->GetCenterPosition().x && rock->GetCenterPosition().x <= bombPos.x + spacing * 1.5f &&
					bombPos.y - spacing * 1.5f <= rock->GetCenterPosition().y && rock->GetCenterPosition().y <= bombPos.y + spacing * 1.5f)*/
				if (bomb->GetDeltaTime() >= bomb->GetPlayRate() &&
					abs(bombPos.x - rock->GetCenterPosition().x) <= spacing * 1.75f &&
					abs(bombPos.y - rock->GetCenterPosition().y) <= spacing * 1.75f)
				{
					iter = rocks.erase(iter);
				}
				else if (rocks.size() > 0 && iter != rocks.end() - 1)
					++iter;
			}
		}
	}//bomb → rock

	{//bomb → player
		if (!player->GetIsAttacked() && bomb->GetDeltaTime() >= bomb->GetPlayRate() &&
			bombPos.x - spacing * 1.5f < player->GetCenterPosition().x && player->GetCenterPosition().x < bombPos.x + spacing * 1.5f &&
			bombPos.y - spacing * 1.5f < player->GetCenterPosition().y && player->GetCenterPosition().y < bombPos.y + spacing * 1.5f)
		{
			player->AddHp(-1);
			player->SetIsAttacked(true);
		}
	}//bomb → player

	{//bomb → monster
		for (int i = 0; i < monsters.size(); i++)
		{
			if (bomb->GetDeltaTime() >= bomb->GetPlayRate() &&
				bombPos.x - spacing * 1.5f < monsters[i]->GetCenterPosition().x && monsters[i]->GetCenterPosition().x < bombPos.x + spacing * 1.5f &&
				bombPos.y - spacing * 1.5f < monsters[i]->GetCenterPosition().y && monsters[i]->GetCenterPosition().y < bombPos.y + spacing * 1.5f)
			{
				monsters[i]->AddHp(-1);
				monsters[i]->SetIsAttacked(true);
			}
		}
	}//bomb → monster
}

void IsaacDemo::Restart()
{
	roomNum = 0;
	player->SetPosition(Vector3(WinMaxWidth * 0.5f - spacing * 0.5f, WinMaxHeight * 0.5f - spacing * 0.5f, 0));
	player->DeleteTear();
	player->SetDefaultHp();
	bomb->SetIsDownE(false);
	rocks.clear();
	monsters.clear();
}
