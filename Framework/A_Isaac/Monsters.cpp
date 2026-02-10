#include "Framework.h"
#include "Monsters.h"

Monsters::Monsters(Vector3 position, Vector3 size)
	:Character(position, size)
{
	this->position = position;
	this->size = size;

	Texture2D* MonsterTex = new Texture2D(TexturePath + L"Monster_.png");
	textureMap.insert(make_pair("Monster", MonsterTex));

	Vector2 MonsterTexSize = Vector2((float)MonsterTex->GetWidth(), (float)MonsterTex->GetHeight());

	AnimationClip* runD = new AnimationClip(L"RunD", MonsterTex, 3, Vector2(0, 0), Vector2(MonsterTexSize.x * 0.75f, MonsterTexSize.y * 0.25f));
	AnimationClip* runL = new AnimationClip(L"RenL", MonsterTex, 3, Vector2(0, MonsterTexSize.y * 0.25f), Vector2(MonsterTexSize.x * 0.75f, MonsterTexSize.y * 0.5f));
	AnimationClip* runU = new AnimationClip(L"runR", MonsterTex, 3, Vector2(0, MonsterTexSize.y * 0.75f), Vector2(MonsterTexSize.x * 0.75f, MonsterTexSize.y));
	AnimationClip* runR = new AnimationClip(L"runU", MonsterTex, 3, Vector2(0, MonsterTexSize.y * 0.5f), Vector2(MonsterTexSize.x * 0.75f, MonsterTexSize.y * 0.75f));
	AnimationClip* idle = new AnimationClip(L"idle", MonsterTex, 1, Vector2(MonsterTexSize.x * 0.25f, 0), Vector2(MonsterTexSize.x * 0.5f, MonsterTexSize.y * 0.25f));

	AnimationClip* AttackedRunD = new AnimationClip(L"AttackedRunD", MonsterTex, 4, Vector2(0, 0), Vector2(MonsterTexSize.x, MonsterTexSize.y * 0.25f));
	AnimationClip* AttackedRunL = new AnimationClip(L"AttackedRunU", MonsterTex, 4, Vector2(0, MonsterTexSize.y * 0.25f), Vector2(MonsterTexSize.x, MonsterTexSize.y * 0.5f));
	AnimationClip* AttackedRunU = new AnimationClip(L"AttackedRunL", MonsterTex, 4, Vector2(0, MonsterTexSize.y * 0.75f), MonsterTexSize);
	AnimationClip* AttackedRunR = new AnimationClip(L"AttackedRunR", MonsterTex, 4, Vector2(0, MonsterTexSize.y * 0.5f), Vector2(MonsterTexSize.x, MonsterTexSize.y * 0.75f));

	animator->SetMoveDownClip(runD);
	animator->SetMoveUpClip(runU);
	animator->SetMoveRightClip(runR);
	animator->SetMoveLeftClip(runL);
	animator->SetIdleClip(idle);

	animator->SetAttackedRunDClip(AttackedRunD);
	animator->SetAttackedRunUClip(AttackedRunU);
	animator->SetAttackedRunLClip(AttackedRunL);
	animator->SetAttackedRunRClip(AttackedRunR);

	Texture2D* IsaacTearsTex = new Texture2D(TexturePath + L"Tears_Fit.png");
	textureMap.insert(make_pair("IsaacTears", IsaacTearsTex));

	Vector2 IsaacTearsTexSize = Vector2((float)IsaacTearsTex->GetWidth(), (float)IsaacTearsTex->GetHeight());

	monsterTearsClip = new AnimationClip(L"MonsterTearsClip", IsaacTearsTex, 4, Vector2(0, 0), IsaacTearsTexSize);

	animRect->SetAnimator(animator);
	animator->SetCurrentAnimClip(idle->GetClipName());
}

Monsters::~Monsters()
{
}

void Monsters::Update()
{
	__super::Update();

	if (isAttacked)
	{
		if (AttackedDeltaTime > AttackedRate)
		{
			isAttacked = false;
			AttackedDeltaTime = 0.0f;
		}
		else
			AttackedDeltaTime += Time::Delta();
	}
	/*if (KeyPress(VK_SPACE))
	{
		TearsDatas temp;
		temp.tearsRect = new AnimationRect(animRect->GetCenterPosition(), size / 4);
		temp.tearsAni = new Animator();
		temp.tearsAni->SetIssacTearsClip(monsterTearsClip);
		temp.tearsRect->SetAnimator(temp.tearsAni);
		temp.tearsAni->SetCurrentAnimClip(monsterTearsClip->GetClipName());
		temp.way = UP;
		tearsDatas.push_back(temp);

		temp.tearsRect = new AnimationRect(animRect->GetCenterPosition(), size / 4);
		temp.tearsAni = new Animator();
		temp.tearsAni->SetIssacTearsClip(monsterTearsClip);
		temp.tearsRect->SetAnimator(temp.tearsAni);
		temp.tearsAni->SetCurrentAnimClip(monsterTearsClip->GetClipName());
		temp.way = DOWN;
		tearsDatas.push_back(temp);


		temp.tearsRect = new AnimationRect(animRect->GetCenterPosition(), size / 4);
		temp.tearsAni = new Animator();
		temp.tearsAni->SetIssacTearsClip(monsterTearsClip);
		temp.tearsRect->SetAnimator(temp.tearsAni);
		temp.tearsAni->SetCurrentAnimClip(monsterTearsClip->GetClipName());
		temp.way = LEFT;
		tearsDatas.push_back(temp);


		temp.tearsRect = new AnimationRect(animRect->GetCenterPosition(), size / 4);
		temp.tearsAni = new Animator();
		temp.tearsAni->SetIssacTearsClip(monsterTearsClip);
		temp.tearsRect->SetAnimator(temp.tearsAni);
		temp.tearsAni->SetCurrentAnimClip(monsterTearsClip->GetClipName());
		temp.way = RIGHT;
		tearsDatas.push_back(temp);
	}*/
}

void Monsters::MonstersMove(Vector3 position)
{
	
	static Vector3 newPos = Values::ZeroVector;
	Vector3 endPos;

	if (abs(GetCenterPosition().x - position.x) < 500 && abs(GetCenterPosition().y - position.y < 500))	//500: 인식범위
	{
		endPos = position;

		D3DXVec3Lerp(&newPos, &GetPositon(), &endPos, 0.25f * Time::Delta());
		Move(newPos);
	}
	else if (!isMoving)
	{
		int tempX = rand() % WinMaxWidth;
		int tempY = rand() % WinMaxHeight;
		if (tempX >= WinMaxWidth - size.x)
			tempX = WinMaxWidth - size.x;
		if(tempY >= WinMaxHeight - size.y)
			tempX = WinMaxHeight - size.y;

		AutoMovePos = Vector3(tempX, tempY, 0);

		isMoving = true;
	}
	else if (isMoving)
	{
		endPos = AutoMovePos;

		D3DXVec3Lerp(&newPos, &GetPositon(), &AutoMovePos, 0.25f * Time::Delta());
		Move(newPos);
	}

	if (AutoMoveDeltaTime > AutoMovePlayTime)
	{
		isMoving = false;
		AutoMoveDeltaTime = 0.0f;
	}
	else
		AutoMoveDeltaTime += Time::Delta();

	if (GetPositon().x > endPos.x)
		animator->PlayMoveLeft(isAttacked);
	else if (GetPositon().x < endPos.x)
		animator->PlayMoveRight(isAttacked);
}

void Monsters::MonstersAutoMove()
{
	
}

void Monsters::Attack(Vector3 position)
{
	if (tearsDatas.size() == 0)
		return;
	else
	{
		vector<TearsDatas>::iterator iter = tearsDatas.begin();
		for (auto tearsData : tearsDatas)
		{
			Vector3 temp = tearsData.tearsRect->GetPosition();
			Vector3 EndPos = Values::ZeroVector;
			static Vector3 newPos = Values::ZeroVector;

			if (tearsData.way == UP)
			{
				EndPos = Vector3(temp.x, WinMaxHeight * 2, 0);
			}
			else if (tearsData.way == DOWN)
			{
				EndPos = Vector3(temp.x, -WinMaxHeight, 0);
			}
			else if (tearsData.way == LEFT)
			{
				EndPos = Vector3(-WinMaxWidth, temp.y, 0);
			}
			else if (tearsData.way == RIGHT)
			{
				EndPos = Vector3(WinMaxWidth * 2, temp.y, 0);
			}

			D3DXVec3Lerp(&newPos, &temp, &EndPos, 0.5f * Time::Delta());
			tearsData.tearsRect->Move(newPos);

			if (tearsData.tearsRect->GetPosition().x >= WinMaxWidth ||
				tearsData.tearsRect->GetPosition().x <= 0 ||
				tearsData.tearsRect->GetPosition().y >= WinMaxHeight ||
				tearsData.tearsRect->GetPosition().y <= 0)
			{
				iter = tearsDatas.erase(iter);
				if (iter != tearsDatas.begin())
				{
					iter = prev(iter);
				}
			}
			tearsData.tearsRect->Update();
			tearsData.tearsRect->Render();

			if (tearsDatas.size() > 0 && iter != tearsDatas.end() - 1)
				iter++;
		}
	}
}
