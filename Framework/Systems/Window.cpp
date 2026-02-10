#include "Framework.h"
#include "Window.h"
#include "Utilities/Gui.h"

D2DDesc Window::desc;	
IObject* Window::mainObj = nullptr;

Window::Window(D2DDesc desc)
{
	WNDCLASSEX wndClass;	//WNDCLASSEX 누르고 F12 눌러봐. 거기 있는거를 이제부터 넣어볼게.

	wndClass.cbClsExtra = 0;	//알 필요 x. 초기화 안 하면 쓰레기 값 들어가서 초기화 했다.
	wndClass.cbWndExtra = 0;	//알 필요 x. 초기화 안 하면 쓰레기 값 들어가서 초기화 했다.
	wndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);	//background이잖아. 창 띄울건데 배경을 하얀색으로 칠할게.
	wndClass.hCursor = LoadCursor(NULL, IDC_ARROW);	//cursor니까 커서겠지 뭐... IDC_ARROW 니까 커서 모양 화살표로 쓸게. LoadCursor니까 걍 컴퓨터에 있는거 로드할게라는거임.
	wndClass.hIcon = LoadIcon(NULL, IDI_WINLOGO);	//뭐 아이콘 LOAD한다는거겠지 뭐..
	wndClass.hIconSm = wndClass.hIcon;	//Sm = small 작은아이콘
	wndClass.hInstance = desc.instance;	//instance 창의 식별자.
	wndClass.lpfnWndProc = (WNDPROC)WndProc;	//메세지 처리함수
	wndClass.lpszMenuName = NULL;	//메뉴이름 안쓸꺼라 NULL 줬다.
	wndClass.lpszClassName = desc.AppName.c_str();	//윈도우 클래스 이름. appname은 여기다가 넣을게.
	wndClass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;	//그냥 스타일인데, 궁금하면 구글 찾아봐.
	wndClass.cbSize = sizeof(WNDCLASSEX);	//sizeof를 통해서 어떤 구조체를 사용하고 있는지 적은거야.

	WORD wHr = RegisterClassEx(&wndClass);	//register니까 등록시켜주는건데 어디로 등록하는건지는 알 필요 x
	assert(wHr != 0);

	//누가 이런걸 외우고 다녀?

	desc.handle = CreateWindowEx	//Ex는 확장의 의미야. 뭘 확장시켜? 알 필요 x
	(
		WS_EX_APPWINDOW
		, desc.AppName.c_str()	//이름 넣어주기
		, desc.AppName.c_str()	//이름 넣어주기
		, WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_OVERLAPPEDWINDOW	//윈도우 스타일
		, CW_USEDEFAULT	//윈도우가 생성될 좌표 x
		, CW_USEDEFAULT	//윈도우가 생성될 좌표 y 아마 왼쪽 위가 (0,0)일거야. default값을 쓰겠다는거야.
		, CW_USEDEFAULT	//가로 넓이.일단 기본 넓이야.
		, CW_USEDEFAULT	//세로 넓이.일단 기본 넓이야.
		, NULL			//막 인터넷에서 탭 하나씩 떼고 그러잖아. 떼임 당한걸 부모라고 하는데 (부모의 핸들인데) 부모가 없다고 했다.
		, (HMENU)NULL	//자식도 없어.
		, desc.instance	//창 instance 넣음
		, NULL	//써본적 x
	);

	RECT rect = { 0, 0, (LONG)desc.width, (LONG)desc.height };	//윈도우 작업 영역을 직사각형. 왼쪽 위가 0,0라는거고.

	UINT centerX = (GetSystemMetrics(SM_CXSCREEN) - desc.width) / 2;	//GetSystemMetrics(SM_CXSCREEN)이거 하면 화면의 넓이가 들어와. width에 1280 넣었어.
	UINT centerY = (GetSystemMetrics(SM_CYSCREEN) - desc.height) / 2;	//center니까 화면의 중심을 잡을려고 하는거야.

	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);	//adjust니까 WindowRect를 조절한다는 거야.

	MoveWindow	//윈도우를 옮긴다
	(
		desc.handle
		, centerX, centerY
		, rect.right - rect.left, rect.bottom - rect.top	//단위는 픽셀이야.
		, TRUE
	);

	ShowWindow(desc.handle, SW_SHOWNORMAL);	//위쪽에 있는 handle에 맞는 윈도우를 보여줘 라는 의미.
	SetForegroundWindow(desc.handle);	//창 띄면 제일 앞에 나오게 해달라는거야. Fore이니까.
	SetFocus(desc.handle);	//Focus를 새로운 창에 맞춰달라는거야.

	ShowCursor(true);	//커서 보이게 해주세요.

	Window::desc = desc;	//매개변수로 넘어온거 저장한거야.

}

Window::~Window()
{
	DestroyWindow(desc.handle);	//handle을 날려주세요.
	UnregisterClass(desc.AppName.c_str(), desc.instance);	//아까 register한것도 해제해주세요.
}

WPARAM Window::Run(IObject* mainObj)	//게임이 돌아가는 곳.
{
	this->mainObj = mainObj;

	MSG msg = { 0 };	//메세지겠죠?
	
	Keyboard::Create();
	Time::Create();
	Mouse::Create();
	Graphics::Create();

	Gui::Create();

	this->mainObj->Init();	//뭐가 될지는 모르겠지만 여기서 초기화가 일어나는거야.

	Time::Get()->Start();	//이걸 추가해줘야지 시간이 정상적으로 흘러간다.

	while (true)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))	//PeekMessage는 키보드를 누르면 메세지가 발생하는데, 그런 메세지가 메세지 쿠라는데 담기는데 그걸 하나씩 꺼내보는거야.
														//마치 화투 카드 드로우하는것 처럼. 그 화투 드로우하면 덱에서 그 카드는 없어지는거잖아 GetMessage는 그런거고, PeekMessage는 카드가 여전히 유지 되는거야. 근데 PM_REMOVE써서 어짜피 없어지는건 마찬가지. 그럼 왜 PeekMessage써? Getmessage는 카드가 안 들어오면 진행이 안되기 때문이야.
		{
			if (msg.message == WM_QUIT)	//끈다는 의미야.
				break;
			TranslateMessage(&msg);	//번역하다. 키보드 입력해서 메세지가 들어오면, 그걸 프로그램에서 쓰기 편하게 번역을 해준다는 의미야.
			DispatchMessage(&msg);	//dispatch : 밝혀내다. 메세지 큐에서 메세지 꺼내면, 메세지 처리함수 WndProc에 보내준다~ 라는 의미야.
		}
		else
		{
			MainRender();
		}

	}
	this->mainObj->Destroy();	//여기서 

	Gui::Delete();
	Graphics::Delete();
	Mouse::Delete();
	Time::Delete();
	Keyboard::Delete();

	return msg.wParam;
}

void Window::MainRender()
{
	Time::Get()->Update();	//program.update보다는 위에 있어야 한다. keyboard도.
	Gui::Get()->Update();

	//if (ImGui::GetIO().WantCaptureMouse == false)		//마우스대고 읽어봐.
	{
		Keyboard::Get()->Update();
		Mouse::Get()->Update();
	}
	//else
	{
		//Keyboard::Get()->ResetKeyState();
	}


	mainObj->Update();

	mainObj->PreRender();

	Graphics::Get()->Begin();
	{	//이 코드블록 안에서 그릴꺼야. 
		mainObj->Render();
		mainObj->PostRender();

		mainObj->GUI();
		Graphics::Get()->GUI();
		Gui::Get()->Render();
	}
	Graphics::Get()->End();
}

HWND handle;	//전역변수로 둘게.

LRESULT Window::WndProc(HWND handle, UINT message, WPARAM wParam, LPARAM lParam)	//메세지가 정수로 들어오는데 if 쓰는게 효율적인가? switch가 더 효율적.
{
	if (Gui::Get()->MsgProc(handle, message, wParam, lParam))
		return true;
	if (Gui::Get() && ImGui::GetIO().WantCaptureMouse == false)
		Mouse::Get()->InputProc(message, wParam, lParam);	//Q. 마우스 안의 함수인데 무슨 뜻일까? A. 

	if (message == WM_CREATE)	//생성자 같은 느낌
		::handle = handle;	//전역변수라서 this안쓰고 범위지정자를 쓴다.


	if (message == WM_CLOSE || message == WM_DESTROY)	//일단 하지 않고 두기.
	{
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(handle, message, wParam, lParam);
}
