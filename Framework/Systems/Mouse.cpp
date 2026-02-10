#include "Framework.h"
#include "Mouse.h"

Mouse::Mouse()	
{
	position = D3DXVECTOR3(0, 0, 0);

	wheelStatus = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	wheelOldStatus = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	wheelMoveValue = D3DXVECTOR3(0.0f, 0.0f, 0.0f);

	ZeroMemory(buttonStatus, sizeof(byte) * MAX_INPUT_MOUSE);
	ZeroMemory(buttonOldStatus, sizeof(byte) * MAX_INPUT_MOUSE);
	ZeroMemory(buttonMap, sizeof(byte) * MAX_INPUT_MOUSE);

	ZeroMemory(startDblClk, sizeof(DWORD) * MAX_INPUT_MOUSE);
	ZeroMemory(buttonCount, sizeof(int) * MAX_INPUT_MOUSE);

	timeDblClk = GetDoubleClickTime();
	startDblClk[0] = GetTickCount();

	for (int i = 1; i < MAX_INPUT_MOUSE; i++)
		startDblClk[i] = startDblClk[0];

	DWORD tLine = 0;
	SystemParametersInfo(SPI_GETWHEELSCROLLLINES, 0, &tLine, 0);
}

Mouse::~Mouse()
{
}

void Mouse::Update()
{
	memcpy(buttonOldStatus, buttonStatus, sizeof(buttonOldStatus));	//마우스 어떤 키를 눌렀는지 저장(왼쪽,오른쪽,가운데 중에)

	ZeroMemory(buttonStatus, sizeof(buttonStatus));
	ZeroMemory(buttonMap, sizeof(buttonMap));

	buttonStatus[0] = GetAsyncKeyState(VK_LBUTTON) & 0x8000 ? 1 : 0;	//마우스 왼쪽 버튼 누르면 1반환. 아니면 0반환
	buttonStatus[1] = GetAsyncKeyState(VK_RBUTTON) & 0x8000 ? 1 : 0;	//마우스 오른쪽 버튼 누르면 1반환. 아니면 0반환
	buttonStatus[2] = GetAsyncKeyState(VK_MBUTTON) & 0x8000 ? 1 : 0;	//마우스 가운데 버튼 누르면 1반환. 아니면 0반환
	//3가지 중 한 가지가 저장된다.
	for (DWORD i = 0; i < MAX_INPUT_MOUSE; i++)
	{
		int tOldStatus = buttonOldStatus[i];	
		int tStatus = buttonStatus[i];	

		if (tOldStatus == 0 && tStatus == 1)	//전엔 안 눌렀고, 클릭한 상태
			buttonMap[i] = BUTTON_INPUT_STATUS_DOWN;
		else if (tOldStatus == 1 && tStatus == 0)	//클릭 뗐을 때,
			buttonMap[i] = BUTTON_INPUT_STATUS_UP;
		else if (tOldStatus == 1 && tStatus == 1)	//마우스를 누르고 있는 상황
			buttonMap[i] = BUTTON_INPUT_STATUS_PRESS;
		else	//아예 클릭 안하는 상황
			buttonMap[i] = BUTTON_INPUT_STATUS_NONE;
	}

	POINT point;
	GetCursorPos(&point);	//커서의 좌표를 전체 화면 기준으로 받아온다.
	ScreenToClient(handle, &point);	//전체 화면 기준인 커서의 좌표를 해당 윈도우 기준으로 좌표를 변환해주는 함수다. 1인자 : 윈도우

	wheelOldStatus.x = wheelStatus.x;	//원래 있던 커서의 x 좌표 저장
	wheelOldStatus.y = wheelStatus.y;	//원래 있던 커서의 y 좌표 저장

	wheelStatus.x = float(point.x);	//새로운 커서의 x좌표 저장
	wheelStatus.y = float(point.y);	//새로운 커서의 x좌표 저장

	wheelMoveValue = wheelStatus - wheelOldStatus;	//움직인 x,y좌표 저장



	DWORD tButtonStatus = GetTickCount();	//현재 틱 카운트 저장. 윈도우가 부팅되면, 1초마다 TickCount를 1000씩 증가시킨다.
	for (DWORD i = 0; i < MAX_INPUT_MOUSE; i++)
	{
		if (buttonMap[i] == BUTTON_INPUT_STATUS_DOWN)	//클릭했을 때
		{
			if (buttonCount[i] == 1)
			{
				if ((tButtonStatus - startDblClk[i]) >= timeDblClk)	//2연속 클릭을 더블클릭 시간보다 길게 했을 때(더블 클릭 안했을 때)
					buttonCount[i] = 0;								//다시 초기화
			}
			buttonCount[i]++;

			if (buttonCount[i] == 1)			
				startDblClk[i] = tButtonStatus;	//틱카운트 저장. 후에 클릭할 때 시간 간격차이를 더블클릭시간이랑 비교해보려고 저장함.
		}

		if (buttonMap[i] == BUTTON_INPUT_STATUS_UP)	//클릭을 뗐을 때
		{
			if (buttonCount[i] == 1)
			{
				if ((tButtonStatus - startDblClk[i]) >= timeDblClk)	//눌렀다 뗐을 때, 그 시간 차이가 길면 
					buttonCount[i] = 0;								//다시 0. 
			}
			else if (buttonCount[i] == 2)	//더블클릭 빠르게 했을 때만(마우스를 누르고 떼는것도 포함) 여기로 들어온다.
			{
				if ((tButtonStatus - startDblClk[i]) <= timeDblClk)	//더블클릭 시간보다 짧게 했을 때
					buttonMap[i] = BUTTON_INPUT_STATUS_DBLCLK;		//더블클릭 인정.

				buttonCount[i] = 0;	//다시 초기화
			}
		}//if
	}//for(i)
}

LRESULT Mouse::InputProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_LBUTTONDOWN || message == WM_MOUSEMOVE)
	{
		position.x = (float)LOWORD(lParam);
		position.y = (float)(WinMaxHeight - HIWORD(lParam));
	}

	if (message == WM_MOUSEWHEEL)
	{
		short tWheelValue = (short)HIWORD(wParam);

		wheelOldStatus.z = wheelStatus.z;
		wheelStatus.z += (float)tWheelValue;
	}

	return TRUE;
}
