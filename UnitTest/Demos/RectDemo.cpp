#include "stdafx.h"
#include "RectDemo.h"

#include "Geometris/Rect.h"

void RectDemo::Init()
{
	
	r1 = new Rect(D3DXVECTOR3(0, 0, 0), D3DXVECTOR3(100, 100, 1), 45);
	r2 = new Rect(D3DXVECTOR3(300, 300, 300), D3DXVECTOR3(300, 300, 1), 10);
}

void RectDemo::Destroy()
{
	SAFE_DELETE(r1);
	SAFE_DELETE(r2);
}

void RectDemo::Update()
{
	r1->Update();
	r1->Move();

	r1->CheckIntersect(r2);	

	r2->Update();

	//{
	//	vector<Rect*>::iterator iter = rects.begin();	//시작 위치를 가리키는 이터레이터가 넘어오게 된다.
	//	for (iter; iter != rects.end();)	//++iter이나 iter++이나 상관없어.	end는 진짜 마지막 위치를 가리킨다. 마지막 전 위치가 아니라. back()은 마지막 전 위치였다.
	//	{
	//		(*iter)->CheckIntersect(r2);
	//	}
	//}

}

void RectDemo::Render()
{
	r1->Render();
	r2->Render();
}

void RectDemo::GUI()
{
	r2->GUI();

	/*static bool bOpen = true;
	ImGui::ShowDemoWindow(&bOpen);*/
}
