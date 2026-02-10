#include "stdafx.h"
#include "GUIDemo.h"

void GUIDemo::GUI()
{
	//static D3DXVECTOR3 tempVec3 = D3DXVECTOR3(0, 0, 0);
	//static D3DXCOLOR color = D3DXCOLOR(1, 1, 1, 1);
	////Begin하고 End랑 짝 지어져 있다. 마치 동적할당후, delete랑 비슷해.
	//ImGui::Begin("Test Window");	//1인자 : 창 이름. 2인자 : 윈도우창에 X표시 있잖아.
	//{
	//	ImGui::Text("This is test Text");
	//	ImGui::InputFloat3("Pos", tempVec3, 1);	//1인자 : 진짜 라벨. 식별자 붙이는거. 3인자 : 소숫점 몇 번째까지 나오게 할꺼?
	//	ImGui::SliderFloat3("Pos1", tempVec3, -300, 300, "%.1f");	//5인자 : 몇 번째까지 나오게 하는거?

	//	if (ImGui::BeginMenu("Menu"))
	//	{
	//		ImGui::ColorEdit4("Color", color);
	//		

	//		ImGui::EndMenu();
	//	}
	//}
	//ImGui::End();

	//ImGui::Begin("Test Window");	//창 이름을 똑같이 하면 위에 창에 추가되는거야.
	//{
	//	ImGui::ColorPicker4("Color1", color);
	//}
	//ImGui::End();

	//static bool bOpen = true;
	//ImGui::Begin("Test Window3", &bOpen, ImGuiWindowFlags_NoResize);	//3인자 : 걍 플래그인데, 신기한거 많이 있음. 외울수 없고 걍 하나하나 해봐.

	//ImGui::End();

}
