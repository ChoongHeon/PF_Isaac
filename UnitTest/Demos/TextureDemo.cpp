#include "stdafx.h"
#include "TextureDemo.h"

#include "Geometris/TextureRect.h"

void TextureDemo::Init()
{
	tr1 = new TextureRect({ 0, 0, 0 }, { WinMaxWidth,WinMaxHeight, 1 }, 0);	//매개변수로 자료형 안쓰고 중괄호 써도 된다.
	
	D3DX11_IMAGE_LOAD_INFO loadInfo;
	loadInfo.Width = 512;
	loadInfo.Height = 512;

	texture = new Texture2D(TexturePath + L"Chicken.jpg", &loadInfo);
	tr1->SetSRV(texture->GetSRV());

	vector<D3DXCOLOR> pixels;
	D3D11_TEXTURE2D_DESC desc = texture->ReadPixel(texture->GetFormat(), &pixels);

	//texture->SaveTexture(L"./saved1.png", desc, pixels);
	//여기까지 적고 실행하면 뜨는데 색깔이 약간 톤 다운돼있다. 이유는 위에 desc의 format형식 확인해봐. SRGB라 돼있잖아. 이거랑 RGB랑 색이 좀 다르대. 연두색은 잘 모르겠는데 보라색은 확연히 차이가 나네.
	texture->SaveTexture(L"./saved.png");
}

void TextureDemo::Destroy()
{
	SAFE_DELETE(tr1);
}

void TextureDemo::Update()
{
	//tr1->Update();
	tr1->Move();
}

void TextureDemo::Render()
{
	tr1->Render();
}

void TextureDemo::GUI()
{
	tr1->GUI();
}
