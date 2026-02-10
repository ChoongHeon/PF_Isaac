#pragma once

struct D2DDesc	//desc 만나면 description라고 생각해. 창에 대한 값들을 얘가 가지고 있다고 생각하면 돼. ex) 창의 크기.
{
	wstring AppName;	//wstring은 창의 이름. 마치 비쥬얼스튜디오 창 위에 Microsoft Visual Studio 이름처럼. 역시 백문이 불여일견.
	HINSTANCE instance;
	HWND handle;
	UINT width;		//띄어논 창의 가로 크기
	UINT height;	//띄어논 창의 높이 크기
};

class Window
{
public:
	Window(D2DDesc desc);
	~Window();

	WPARAM Run(IObject* mainObj);

	static void MainRender();	//static 변수 쓸 거라, static으로 해줌.
private:
	static LRESULT CALLBACK	WndProc(HWND handle, UINT message, WPARAM wParam, LPARAM lParam);	//CALLBACK 머에요? 아직 알 필요 X
	static D2DDesc desc;	

	static IObject* mainObj;
};
