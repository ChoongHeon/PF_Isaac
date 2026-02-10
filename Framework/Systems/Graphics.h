#pragma once

class D3DEnumAdapterInfo;
class D3DEnumOutputInfo;	//여기 위에다가 적는 이유는 함수..그거랑 마찬가지. 왜 함수도 머리,몸통 밑에 정의하면 안떴잖아. 머리는 위에 있어야 함.

class Graphics : public SingletonBase<Graphics>	//템플릿인데 Graphics형으로 만들거야.	Q. <>여기 들어가는게 좀 애매하네. 무슨 의미지?
{
public:
	friend class SingletonBase<Graphics>;	//private에 있는 생성자에 접근하기 위해서 friend썼다. 구문이 신기하게 생겼지?

	void Resize(const UINT& width, const UINT& height);
	void SetViewport(const UINT& width, const UINT& height);

	ID3D11Device* GetDevice() { return device; }
	ID3D11DeviceContext* GetDC() { return deviceContext; }

	void Begin();
	void End();

	void GUI();
	
	D3DXCOLOR GetClearColor() { return clearColor; }
	void InitViewport();
private:
	void CreateSwapChain();
	void CreateRenderTargetView();
	void DeleteSurface();

	void EnumerateAdapters();
	bool EnumerateAdapterOutput(D3DEnumAdapterInfo* adapterInfo);
	void SetGPUInfo();

		
private:
	Graphics();
	~Graphics();

private:
	ID3D11Device* device = nullptr;
	ID3D11DeviceContext* deviceContext = nullptr;

	IDXGISwapChain* swapChain = nullptr;
	ID3D11RenderTargetView* rtv = nullptr;
	D3D11_VIEWPORT viewport;
	D3DXCOLOR clearColor = 0xFF555566;	//16진수. 인데 값이 어떻게 들어가?
	
	//갈아 엎을게.
	
	UINT numerator = 0;	//분자
	UINT denomiator = 1;	//분모

	UINT gpuMemorySize = 0;
	wstring gpuDesc = L"";
	string gpuName = "";

	vector<D3DEnumAdapterInfo*> adapterInfos;
	int selectedAdapterIndex = 0;

	bool bVsync = false;
};

/*
DXGI 기본적인 역할
그래픽카드 정보의 열거
디스플레이 모드의 열거
출력장치의 나열
스왑체인 생성(더블 버퍼링)
*/

class D3DEnumAdapterInfo
{
public:
	~D3DEnumAdapterInfo();

	UINT adapterOrdinal = 0;	//서수(첫 번째, 두 번째 이런거...)
	IDXGIAdapter1* adapter = nullptr;
	DXGI_ADAPTER_DESC1 adapterDesc;

	class D3DEnumOutputInfo* outputInfo = nullptr;	//전방선언
private:
	const D3DEnumAdapterInfo& operator =	//애초에 복사가 안된다.
		(const D3DEnumAdapterInfo& rhs);
};

class D3DEnumOutputInfo
{
public:
	~D3DEnumOutputInfo();

	IDXGIOutput* output = nullptr;
	DXGI_OUTPUT_DESC outputDesc;

	UINT numerator = 0;
	UINT denominator = 1;

private:
	const D3DEnumOutputInfo& operator =
		(const D3DEnumOutputInfo& rhs);
};