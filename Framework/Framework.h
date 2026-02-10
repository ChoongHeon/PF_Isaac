#pragma once

#define NOMINMAX	//minmax함수 안쓸게라는 뜻이야.

#ifdef _DEBUG
#pragma comment(linker, "/entry:WinMainCRTStartup /subsystem:console")
#endif

#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <string>
#include <iomanip>
#include <Windows.h>	
#include <functional>
#include <assert.h>
#include <vector>	//STL안에 들어 있는 것 : Standard Templete Library. 템플릿이라 여러 자료형을 넣을 수 있다(?) STL특 : 1. 속도는 빠르지 않지만, 매우 안정적이다. 전세계사람들이 사용하니 얼마나 피드백을 하겠어.
					//STL 목록들 : Vector, List, Set, Map, Queue, Stack. 각각의 장단점들이 있다. 
					//벡터는 배열에 추가 많이 하고, 입출력이 잦을 때 쓰는게 좋다. 
#include <fstream>	//istream, ostream 같은게 들어있다.
#include <unordered_map>

using namespace std;

//라이브러리 링크를 해주어야 한다. DirectX
#include <d3dcompiler.h>
#include <d3d11.h>
#include <D3DX10math.h>
#include <D3DX11async.h>	//async. sync가 동기화잖아. a = not. 합쳐서 비동기란 뜻이야. 런타임중에 새롭게 불러오는걸 비동기라고 한다. 그냥 그렇다고 알면 됨.

#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "d3dx10.lib")
#pragma comment(lib, "d3dx11.lib")

#include "../_Libraries/ImGui/imgui.h"
#include "../_Libraries/ImGui/imgui_internal.h"
#include "../_Libraries/ImGui/imgui_impl_dx11.h"
#include "../_Libraries/ImGui/imgui_impl_win32.h"
#pragma comment(lib, "ImGui/ImGui.lib")

//FMOD
#pragma comment(lib, "FMod/fmodex_vc.lib")

//DirectXTex
#include "../_Libraries/DirectXTex/DirectXTex.h"
#pragma comment(lib, "DirectXTex/DirectXTex.lib")
//jsoncpp
#include <../_Libraries/Json/json.h>

#pragma comment(lib, "Json/jsoncpp.lib")

using namespace DirectX;
using namespace DirectXTex;


typedef D3DXVECTOR2 Vector2;
typedef D3DXCOLOR	Color;
typedef D3DXVECTOR3 Vector3;
typedef D3DXMATRIX	Matrix;
typedef UINT		uint;

//매크로 추가할게
#define SAFE_RELEASE(p) {if(p) {p->Release(); p = nullptr;}}	//com interface는 우리가 함부로 지우지 못해서 delete대신에 사용한다.
#define SAFE_DELETE(p){if(p) {delete(p); p = nullptr;}}	//매크로 지시 다음에 함수도 가능해. 내려쓰지 말고 한 줄 안에 써야 해.
#define SAFE_DELETE_ARRAY(p){if(p) {delete[](p); p = nullptr;}}

#define WinMaxWidth 1280
#define WinMaxHeight 720	

const wstring ShaderPath = L"../_Shaders/";
const wstring TexturePath = L"../_Textures/";
const wstring TileMapDataPath = L"../_Resources/_TileMapDatas/";

extern HWND handle;	//extern 뜻이 어딘가에 전역변수로 선언이 되어 있다. 그러니 미리 컴파일된 헤더 쓰는 모든 파일들이 쓸 수 있다~ 이런말이야.
					//먼가 클래스 내에서 static역할을, 전체파일에서 쓴 느낌이네.

#include "Interfaces/IObject.h"
#include "Utilities/SingletonBase.h"
#include "Utilities/String.h"
#include "Utilities/Path.h"

#include "Systems/Graphics.h"
#include "Systems/Keyboard.h"
#include "Systems/Time.h"
#include "Systems/Mouse.h"

#define DEVICE Graphics::Get()->GetDevice()
#define DC Graphics::Get()->GetDC()

#define CHECK(p) assert(SUCCEEDED(p))

#include "Renders/Resources/VertexType.h"
#include "Renders/Resources/ShaderBuffer.h"
#include "Renders/Resources/GlobalBuffers.h"
#include "Renders/Resources/Texture2D.h"

#include "Renders/IA/VertexBuffer.h"
#include "Renders/IA/IndexBuffer.h"
#include "Renders/IA/InputLayout.h"

#include "Renders/Shaders/VertexShader.h"
#include "Renders/Shaders/PixelShader.h"

#include "Renders/States.h"

#include "Utilities/DirectHelpers.h"
#include "Systems/Camera.h"

#include "Utilities/FileStream.h"
#include "Utilities/Json.h"
