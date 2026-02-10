#include "Framework.h"
#include "PixelShader.h"

PixelShader::~PixelShader()
{
	Clear();
}

void PixelShader::Create(const wstring path,const string entryName)
{
	this->path = path;
	this->entryName = entryName;

	CompileShader(path, entryName, "ps_5_0", &blob);	//blob에 컴파일된 데이터를 넣은거야.
	HRESULT hr = DEVICE->CreatePixelShader
	(
		blob->GetBufferPointer(),
		blob->GetBufferSize(),
		nullptr,	//앞으로 신경 안 써도 되는부분.
		&shader
	);
	CHECK(hr);
}

void PixelShader::Clear()
{
	SAFE_RELEASE(shader);
	SAFE_RELEASE(blob);
}

void PixelShader::SetShader()
{
	DC->PSSetShader(shader, nullptr, 0);
}
