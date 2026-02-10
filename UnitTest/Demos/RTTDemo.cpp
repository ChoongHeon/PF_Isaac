#include "stdafx.h"
#include "RTTDemo.h"

#include "Utilities/RenderTexture.h"
#include "Geometris/TextureRect.h"

void RTTDemo::Init()
{
	rt = new RenderTexture();
	rt->Init();	//rtv만들었는데 그릴게 없다 아직. 그래서 texturerect추가했음.

	rtt = new TextureRect(D3DXVECTOR3(WinMaxWidth - 400 * WinMaxWidth / WinMaxHeight, WinMaxHeight - 400, 1), D3DXVECTOR3(400 * WinMaxWidth / WinMaxHeight, 400, 1), 0);	//우측 상단에 뜨는거
	//rtt = new TextureRect(D3DXVECTOR3(0, 0, 0), D3DXVECTOR3(WinMaxWidth,WinMaxHeight, 1), 0);
	rtt->SetShader(ShaderPath + L"VertexRTT.hlsl");

	tr1 = new TextureRect(D3DXVECTOR3(100, 100, 1), D3DXVECTOR3(100, 100, 1), 0);
	tr1->SetSRV(TexturePath + L"BillGates.jpg");
	tr2 = new TextureRect(D3DXVECTOR3(400, 400, 1), D3DXVECTOR3(100, 100, 1), 0);
	tr2->SetSRV(TexturePath + L"Chicken.jpg");
}

void RTTDemo::Destroy()
{
	SAFE_DELETE(rt);
	SAFE_DELETE(rtt);
	SAFE_DELETE(tr1);
	SAFE_DELETE(tr2);
}

void RTTDemo::Update()
{
	tr1->Move();
	
	if (Keyboard::Get()->Down(VK_SPACE))
		rt->SaveTexture(L"./test.png");
}

void RTTDemo::PreRender()
{
	Graphics::Get()->InitViewport();	//뷰포트 세팅했다. 이거 쓸려고 InitViewport()만들었나봐.
	rt->RenderToTexture();	//OM단계 세팅했어. rt에 있는 Rendertargetview에 지금 그리는 중이야.
	{
		tr1->Render();
		tr2->Render();
	}
}

void RTTDemo::Render()
{
	tr1->Render();
	tr2->Render();

	rtt->SetSRV(rt->GetSRV());
	rtt->Render();	//쉐이더 리소스 뷰를 여기다가 세팅할꺼야.
}

void RTTDemo::GUI()
{
}
