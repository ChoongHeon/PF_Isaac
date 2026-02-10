#include "Framework.h"
#include "Graphics.h"

Graphics::Graphics()
{
	SetGPUInfo();
	CreateSwapChain();
}

Graphics::~Graphics()
{
	SAFE_RELEASE(rtv);
	SAFE_RELEASE(swapChain)
	SAFE_RELEASE(deviceContext)
	SAFE_RELEASE(device);
}

void Graphics::Resize(const UINT & width, const UINT & height)
{
	DeleteSurface();
	{
		HRESULT hr = swapChain->ResizeBuffers
		(
			0,
			width,
			height,
			DXGI_FORMAT_UNKNOWN,
			0
		);
	}
	CreateRenderTargetView();
	SetViewport(width, height);
}

void Graphics::SetViewport(const UINT & width, const UINT & height)
{
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;
	viewport.Width = (float)width;
	viewport.Height = (float)height;
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;
}

void Graphics::Begin()
{
	InitViewport();
	deviceContext->OMSetRenderTargets(1, &rtv, nullptr);	
	deviceContext->ClearRenderTargetView(rtv, clearColor);	
}

void Graphics::End()
{
	HRESULT hr = swapChain->Present(bVsync == true ? 1 : 0, 0);	
	assert(SUCCEEDED(hr));
}

void Graphics::GUI()
{
	/*ImGui::BeginMainMenuBar();
	{
		if (ImGui::BeginMenu("SystemInfo"))
		{
			ImGui::Checkbox("VSync", &bVsync);
			
			ImGui::TextColored(ImVec4(1, 1, 1, 1), gpuName.c_str());
			ImGui::EndMenu();
		}
	}
	ImGui::EndMainMenuBar();*/
}

void Graphics::InitViewport()
{
	deviceContext->RSSetViewports(1, &viewport);
}

void Graphics::CreateSwapChain()
{
	SAFE_RELEASE(device);
	SAFE_RELEASE(deviceContext);
	SAFE_RELEASE(swapChain);

	DXGI_SWAP_CHAIN_DESC desc;	
	ZeroMemory(&desc, sizeof(DXGI_SWAP_CHAIN_DESC));
	desc.BufferDesc.Width = 0;	
	desc.BufferDesc.Height = 0;	
	if (bVsync)
	{
		desc.BufferDesc.RefreshRate.Numerator = adapterInfos[0]->outputInfo->numerator;
		desc.BufferDesc.RefreshRate.Denominator = adapterInfos[0]->outputInfo->denominator;
	}
	else
	{
		desc.BufferDesc.RefreshRate.Numerator = 0;
		desc.BufferDesc.RefreshRate.Denominator = 1;
	}
	desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;	
	desc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;	
	desc.BufferCount = 1;	
	desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;	
	desc.SampleDesc.Count = 1;
	desc.SampleDesc.Quality = 0;
	desc.OutputWindow = handle;
	desc.Windowed = true; 
	desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	vector<D3D_FEATURE_LEVEL> featureLevel
	{
		D3D_FEATURE_LEVEL_11_1,	
		D3D_FEATURE_LEVEL_11_0,
		D3D_FEATURE_LEVEL_10_1,
		D3D_FEATURE_LEVEL_10_0,
	};

	UINT maxVideoMemory = 0;
	for (UINT i = 0; i < adapterInfos.size(); i++)
	{
		if (adapterInfos[i]->adapterDesc.DedicatedVideoMemory > maxVideoMemory)
		{
			maxVideoMemory = adapterInfos[i]->adapterDesc.DedicatedVideoMemory;
			selectedAdapterIndex = i;
		}
	}

	numerator = adapterInfos[0]->outputInfo->numerator;	//adapterInfos[0] : 내장된 그래픽카드야. 윈도우 찾기 dxdiag 해봐.
	denomiator = adapterInfos[0]->outputInfo->denominator;

	gpuMemorySize = adapterInfos[selectedAdapterIndex]->adapterDesc.DedicatedVideoMemory;
	gpuDesc = adapterInfos[selectedAdapterIndex]->adapterDesc.Description;


	UINT creationFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;	//directx2D용 라이브러리에서만 지원되는 resources들도 우리가 쓸 수 있게 해주세요. 우리는 지금 3D를 쓰고 있거든.

#if defined(_DEBUG)	//디버그 모드일 때는 위에다가 더해서, 여기로 들어간다.
	creationFlags |= D3DCOMPILE_PREFER_FLOW_CONTROL 
		| D3DCOMPILE_DEBUG 
		| D3DCOMPILE_SKIP_OPTIMIZATION;	//이런 옵션들을 줌으로써 좀 더 빠르게 실행할 수 있다. 스킵하는거니까.
#endif
	
	HRESULT hr = D3D11CreateDeviceAndSwapChain	
	(	
		adapterInfos[selectedAdapterIndex]->adapter,	//그래픽카드 선택해서 넣는 자리
		D3D_DRIVER_TYPE_UNKNOWN,	
		nullptr,	
		0,		//creationFlags가 들어가는 자리.
		featureLevel.data(),	
		featureLevel.size(),	
		D3D11_SDK_VERSION,	
		&desc,
		&swapChain,
		&device,
		nullptr,
		&deviceContext
	);
	assert(SUCCEEDED(hr));

	Resize(WinMaxWidth, WinMaxHeight);

	gpuName.assign(gpuDesc.begin(), gpuDesc.end());
}

void Graphics::CreateRenderTargetView()
{
	ID3D11Texture2D* backBuffer = nullptr;	
	HRESULT hr = swapChain->GetBuffer
	(
		0,
		__uuidof(ID3D11Texture2D),
		(void**)&backBuffer
	);
	assert(SUCCEEDED(hr));

		hr = device->CreateRenderTargetView
	(
		backBuffer,
		nullptr,
		&rtv
	);
	assert(SUCCEEDED(hr));
	SAFE_RELEASE(backBuffer);
}

void Graphics::DeleteSurface()
{
	SAFE_RELEASE(rtv);
}

void Graphics::EnumerateAdapters()
{
	IDXGIFactory1* factory;
	if(FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void**)&factory)))	//정확한이해x. 만들 때 factory먼저 만든다고 생각해(?)
		return;

	UINT index = 0;
	while (true)	//어댑터 정보들을 불러오는 과정이야.
	{
		IDXGIAdapter1* adapter = nullptr;
		HRESULT hr = factory->EnumAdapters1(index, &adapter);	//0번째의 adapter를 넣어주겠다.
		if (hr == DXGI_ERROR_NOT_FOUND)	//못 찾으면 터뜨리기.
			break;
		CHECK(hr);

		D3DEnumAdapterInfo* adapterInfo = new D3DEnumAdapterInfo();
		ZeroMemory(adapterInfo, sizeof(D3DEnumAdapterInfo));
		adapterInfo->adapterOrdinal = index;	//번호 넣기.
		adapter->GetDesc1(&adapterInfo->adapterDesc);	//정보 넣기.
		adapterInfo->adapter = adapter;	//객채 넣기.

		EnumerateAdapterOutput(adapterInfo);
		adapterInfos.push_back(adapterInfo);

		index++;
	}
	SAFE_RELEASE(factory);
}

bool Graphics::EnumerateAdapterOutput(D3DEnumAdapterInfo * adapterInfo)
{
	IDXGIOutput* output = nullptr;
	HRESULT hr = adapterInfo->adapter->EnumOutputs(0, &output);
	if (DXGI_ERROR_NOT_FOUND == hr)
		return false;
	/*
		해상도
		감마 설정
	*/
	
	D3DEnumOutputInfo* outputInfo = new D3DEnumOutputInfo();
	ZeroMemory(outputInfo, sizeof(D3DEnumOutputInfo));

	hr = output->GetDesc(&outputInfo->outputDesc);
	CHECK(hr);

	outputInfo->output = output;

	UINT numModes = 0;
	DXGI_MODE_DESC* displayModes = nullptr;
	DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;	

	hr = output->GetDisplayModeList
	(	format,
		DXGI_ENUM_MODES_INTERLACED,
		&numModes,	//mode가 몇 개인지 몰라서 이렇게 넣음. 이렇게 해 놓으면 갯수 바꾸면 들어오겠지 뭐.
		nullptr	//여기에 mode를 넣나봐.
	);
	CHECK(hr);

	displayModes = new DXGI_MODE_DESC[numModes];
	hr = output->GetDisplayModeList
	(
		format,
		DXGI_ENUM_MODES_INTERLACED,	//알 필요 x
		&numModes,
		displayModes
	);
	CHECK(hr);

	for (UINT i = 0; i < numModes; i++)
	{
		bool bCheck = true;	
		bCheck &= displayModes[i].Width == WinMaxWidth;		//displayModes에 화면 해상도에 관한 정보들이 들어가있다.
		bCheck &= displayModes[i].Height == WinMaxHeight;	//화면에 맞는 해상도를 넣는거야.

		if (bCheck)	//비트연산?
		{
			outputInfo->numerator = displayModes[i].RefreshRate.Numerator;
			outputInfo->denominator = displayModes[i].RefreshRate.Denominator;
		}
	}
	adapterInfo->outputInfo = outputInfo;	//주소만 넘겨주고 있다.(?)
	SAFE_DELETE_ARRAY(displayModes);
	return true;
}

void Graphics::SetGPUInfo()
{
	EnumerateAdapters();
}

D3DEnumAdapterInfo::~D3DEnumAdapterInfo()
{
	SAFE_RELEASE(adapter);
	SAFE_DELETE(outputInfo);
}

D3DEnumOutputInfo::~D3DEnumOutputInfo()
{
	SAFE_RELEASE(output);
}
