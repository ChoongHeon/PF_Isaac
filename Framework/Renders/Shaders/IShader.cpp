#include "Framework.h"
#include "IShader.h"

void IShader::CompileShader(wstring path, string entryname, string profile, ID3DBlob ** blob)
{
	ID3DBlob* error = nullptr;
	HRESULT hr = D3DCompileFromFile
	(
		path.c_str(),
		nullptr,
		nullptr,
		entryName.c_str(),
		profile.c_str(),
		D3DCOMPILE_ENABLE_STRICTNESS,	//flag을 0 줬었는데, 이번엔 한 번 줘봤다. 엄격하게 검사해달라 이 말이야.
		0,
		blob,
		&error	//에러 메세지가 있다면, 2진 데이터 정보가 이쪽으로 들어간다.	assert보다 훨씬 더 구체적이다.
	);
	CheckShaderError(hr, error);
	SAFE_RELEASE(error);

}

void IShader::CheckShaderError(HRESULT hr, ID3DBlob * error)	//그 에러메세지를 여기서 문자열로 바꿔서 호출해줄게.
{
	if (FAILED(hr))	//에러가 뜨면 hr에 1 이상이 들어가서 FAILED가 성립되는거야. 에러가 안 뜨면 S_OK가 들어가서 0 취급됨. 
					//Q.그럼 hr이 0이 나와야지 실패가 아니라는건데, 0이 나온다는게 뭔 말이야? A.0이 아니라 S_OK가 나오는데 이 값이 0x00000000이거야.
	{
		if (error)
		{
			string str = (const char*)error->GetBufferPointer();	//2진 데이터가 저장되어있는데 그 데이터의 시작 정보가 들어간다.
			MessageBoxA(NULL, str.c_str(), "Shader Error", MB_OK);
		}
		CHECK(false);
	}
}
