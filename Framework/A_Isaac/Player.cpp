#include "Framework.h"
#include "Player.h"
 
Player::Player(Vector3 position, Vector3 size)
	:Character(position, size)
{
	this->position = position;
	this->size = size;
	hp = 6;

	//Chracter
	Texture2D* IsaacTex = new Texture2D(TexturePath + L"Isaac.png");
	textureMap.insert(make_pair("Issac", IsaacTex));

	Vector2 IsaacTexSize = Vector2((float)IsaacTex->GetWidth(), (float)IsaacTex->GetHeight());

	AnimationClip* runD = new AnimationClip(L"RunD", IsaacTex, 3, Vector2(0, 0), Vector2(IsaacTexSize.x * 0.75f, IsaacTexSize.y * 0.25f));
	AnimationClip* runL = new AnimationClip(L"RenL", IsaacTex, 3, Vector2(0, IsaacTexSize.y * 0.25f), Vector2(IsaacTexSize.x * 0.75f, IsaacTexSize.y * 0.5f));
	AnimationClip* runU = new AnimationClip(L"runR", IsaacTex, 3, Vector2(0, IsaacTexSize.y * 0.75f), Vector2(IsaacTexSize.x * 0.75f, IsaacTexSize.y));
	AnimationClip* runR = new AnimationClip(L"runU", IsaacTex, 3, Vector2(0, IsaacTexSize.y * 0.5f), Vector2(IsaacTexSize.x * 0.75f, IsaacTexSize.y * 0.75f));
	AnimationClip* idle = new AnimationClip(L"idle", IsaacTex, 1, Vector2(IsaacTexSize.x * 0.25f, 0), Vector2(IsaacTexSize.x * 0.5f, IsaacTexSize.y * 0.25f));

	AnimationClip* AttackedRunD = new AnimationClip(L"AttackedRunD", IsaacTex, 4, Vector2(0, 0), Vector2(IsaacTexSize.x, IsaacTexSize.y * 0.25f));
	AnimationClip* AttackedRunL = new AnimationClip(L"AttackedRunU", IsaacTex, 4, Vector2(0, IsaacTexSize.y * 0.25f), Vector2(IsaacTexSize.x, IsaacTexSize.y * 0.5f));
	AnimationClip* AttackedRunU = new AnimationClip(L"AttackedRunL", IsaacTex, 4, Vector2(0, IsaacTexSize.y * 0.75f), IsaacTexSize);
	AnimationClip* AttackedRunR = new AnimationClip(L"AttackedRunR", IsaacTex, 4, Vector2(0, IsaacTexSize.y * 0.5f), Vector2(IsaacTexSize.x, IsaacTexSize.y * 0.75f));

	animator->SetMoveDownClip(runD);
	animator->SetMoveUpClip(runU);
	animator->SetMoveRightClip(runR);
	animator->SetMoveLeftClip(runL);
	animator->SetIdleClip(idle);

	animator->SetAttackedRunDClip(AttackedRunD);
	animator->SetAttackedRunUClip(AttackedRunU);
	animator->SetAttackedRunLClip(AttackedRunL);
	animator->SetAttackedRunRClip(AttackedRunR);
	
	animRect->SetAnimator(animator);
	animator->SetCurrentAnimClip(idle->GetClipName());
	//Chracter


	//Tears
	Texture2D* IsaacTearsTex = new Texture2D(TexturePath + L"Tears_Fit.png");
	textureMap.insert(make_pair("IsaacTears", IsaacTearsTex));

	Vector2 IsaacTearsTexSize = Vector2((float)IsaacTearsTex->GetWidth(), (float)IsaacTearsTex->GetHeight());

	TearsClip = new AnimationClip(L"IsaacTearsClip", IsaacTearsTex, 4, Vector2(0, 0), IsaacTearsTexSize);
}

Player::~Player()
{
}

void Player::Update()
{
	__super::Update();
	PlayerMove();

	if(KeyDown(VK_UP))	//키 누를 때최초 한번 실행
		CreateTear(UP);
	else if(KeyDown(VK_DOWN))
		CreateTear(DOWN);
	else if (KeyDown(VK_LEFT))
		CreateTear(LEFT);
	else if (KeyDown(VK_RIGHT))
		CreateTear(RIGHT);

	if (KeyPress(VK_UP))
		if (deltaTime > playRate)
		{
			CreateTear(UP);
			deltaTime = 0.0f;
		}
		else
			deltaTime += Time::Delta();
	else if (KeyPress(VK_DOWN))
		if (deltaTime > playRate)
		{
			CreateTear(DOWN);
			deltaTime = 0.0f;
		}
		else
			deltaTime += Time::Delta();
	else if (KeyPress(VK_LEFT))
		if (deltaTime > playRate)
		{
			CreateTear(LEFT);
			deltaTime = 0.0f;
		}
		else
			deltaTime += Time::Delta();
	else if (KeyPress(VK_RIGHT))
		if (deltaTime > playRate)
		{
			CreateTear(RIGHT);
			deltaTime = 0.0f;
		}
		else
			deltaTime += Time::Delta();
	else
		deltaTime = 0.0f;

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
}

void Player::PlayerMove()
{
	__super::Move();


	if (KeyPress(VK_UP))
		animator->PlayMoveUp(isAttacked);
	else if (KeyPress(VK_DOWN))
		animator->PlayMoveDown(isAttacked);
	else if (KeyPress(VK_LEFT))
		animator->PlayMoveLeft(isAttacked);
	else if (KeyPress(VK_RIGHT))
		animator->PlayMoveRight(isAttacked);
	else
	{
		if (KeyPressUp)
			animator->PlayMoveUp(isAttacked);
		else if (KeyPressDown)
			animator->PlayMoveDown(isAttacked);
		else if (KeyPressLeft)
			animator->PlayMoveLeft(isAttacked);
		else if (KeyPressRight)
			animator->PlayMoveRight(isAttacked);
		else
			animator->PlayMoveIdle(isAttacked);
	}
}

void Player::Attack()
{
	if (tearsDatas.size() == 0)
		return;
	else
	{
		vector<TearsDatas>::iterator iter = tearsDatas.begin();		//이렇게 삭제가 많이 일어나면 벡터보다 링크 구조가 더 좋겠다.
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

			D3DXVec3Lerp(&newPos, &temp, &EndPos, 0.75f * Time::Delta());
			tearsData.tearsRect->Move(newPos);

			if (tearsData.tearsRect->GetPosition().x >= WinMaxWidth ||
				tearsData.tearsRect->GetPosition().x <= 0 ||
				tearsData.tearsRect->GetPosition().y >= WinMaxHeight ||
				tearsData.tearsRect->GetPosition().y <= 0)
			{
				iter = tearsDatas.erase(iter);
				if (iter != tearsDatas.begin())
					iter = prev(iter);
			}
			tearsData.tearsRect->Update();
			tearsData.tearsRect->Render();

			if (tearsDatas.size() > 0 && iter != tearsDatas.end() - 1)	//iter의 end를 찾으려 하는데 다 지워서 없는 벡터라 못찾아서 계속 터짐. (range반복을 안쓰면 됐지만)
				iter++;
		}
	}
}

void Player::CreateTear(TearsVector way)
{
	TearsDatas temp;
	temp.tearsRect = new AnimationRect(animRect->GetCenterPosition(), size / 2);
	temp.tearsAni = new Animator();
	temp.tearsAni->SetIssacTearsClip(TearsClip);
	temp.tearsRect->SetAnimator(temp.tearsAni);
	temp.tearsAni->SetCurrentAnimClip(TearsClip->GetClipName());
	temp.way = way;
	tearsDatas.push_back(temp);
}

void Player::DeleteTear(int num)
{
	vector<TearsDatas>::iterator iter = tearsDatas.begin();
	if (tearsDatas.size() > 1)
		iter += num;

	iter = tearsDatas.erase(iter);

	if (iter != tearsDatas.begin())
		iter = prev(iter);
}
