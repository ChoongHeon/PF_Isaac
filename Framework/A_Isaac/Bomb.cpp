#include "Framework.h"
#include "Bomb.h"

Bomb::Bomb(Vector3 position, Vector3 size)
	: Character(position,size)
{
	this->position = position;
	this->size = size;

	Texture2D* bombTex = new Texture2D(TexturePath + L"bomb_.png");
	textureMap.insert(make_pair("Bomb", bombTex));

	AnimationClip* bomb = new AnimationClip(L"bomb", bombTex, 2, Vector2(0, 0), Vector2((float)bombTex->GetWidth(), (float)bombTex->GetHeight()));

	animator->SetBombClip(bomb);

	animRect->SetAnimator(animator);
	animator->SetCurrentAnimClip(bomb->GetClipName());
}

Bomb::~Bomb()
{
}

void Bomb::Update(Vector3 position)
{
	if (KeyDown('E') && isDownE == false)
	{
		bombPos = position;
		SetPosition(bombPos);
		isDownE = true;
	}


	if (isDownE)
	{
		__super::Update();
		if (bombDeltaTime > bombPlayRate)
		{
			isDownE = false;
			bombDeltaTime = 0.0f;
		}
		else
			bombDeltaTime += Time::Delta();
	}
	else
		bombDeltaTime = 0.0f;
}

void Bomb::Render()
{
	if (isDownE)
		__super::Render();
}
