#include "stdafx.h"
#include "RunningGameDemo.h"

#include "Geometris/RunningRect.h"
#include "Geometris/BlurredTexture.h"
#include "Utilities/RenderTexture.h"

void RunningGameDemo::Init()
{
	player = new RunningRect(D3DXVECTOR3(100, 0, 0), D3DXVECTOR3(100, 100, 1));	//일단 바닥에 붙여서 생성
	
	D3DXVECTOR3 position = D3DXVECTOR3(0, 0, 0);
	D3DXVECTOR3 size = D3DXVECTOR3(100, 100, 1);
	for (UINT i = 0; i < maxObjCount; i++)
	{
		position.x = WinMaxWidth + spacing * i;
		objs.push_back(new RunningRect(position, size));
	}

	rt = new RenderTexture();
	rt->Init();
	bt = new BlurredTexture(Vector3(0, 0, 0), Vector3(WinMaxWidth, WinMaxHeight, 1));
}

void RunningGameDemo::Destroy()
{
	SAFE_DELETE(rt);
	SAFE_DELETE(bt);

	SAFE_DELETE(player);
	for (RunningRect* obj : objs)
		SAFE_DELETE(obj);
}

void RunningGameDemo::Update()
{
	player->Update();

	if (Keyboard::Get()->Down(VK_SPACE))
		player->Jump();

	for (RunningRect* obj : objs)
	{
		obj->AutoMove();
		if (obj->CheckOut(-100))
		{
			float newPosX = objs.back()->GetPositionX() + spacing;
			obj->Reposition(newPosX);
			rotate(objs.begin(), objs.begin() + 1, objs.end());	//1인자 : rotate시킬 원소. 2인자 : 땡겨질 놈이 누구냐? 그리고 그거 땡기면 또 뒤에거도 땡김. 3인자 : 1인자가 가는 위치.
		}
	}
}

void RunningGameDemo::PreRender()
{
	Graphics::Get()->InitViewport();
	rt->RenderToTexture();
	{
		for (RunningRect* obj : objs)
			obj->Render();
		player->Render();
	}
}

void RunningGameDemo::Render()
{
	bt->SetSRV(rt->GetSRV());
	bt->Render();
}

void RunningGameDemo::GUI()
{
	ImGui::Begin("RunningGame");
	{
		ImGui::SliderFloat("Speed", &RunningRect::speed, 0, 1000, "%.f");	//2인자 static이라서 저렇게 쓰기 가능.
	}
	ImGui::End();

	for (RunningRect* obj : objs)
		obj->GUI();

	bt->GUI();
}
