#pragma once

#include "Framework.h"

class ShaderBuffer
{
public:
	void SetVSBuffer(UINT slot)
	{
		MapData(data, dataSize);
		DC->VSSetConstantBuffers(slot, 1, &buffer);

	}

	void SetPSBuffer(UINT slot)
	{
		MapData(data, dataSize);
		DC->PSSetConstantBuffers(slot, 1, &buffer);
	}

protected:
	ShaderBuffer(void* data, UINT dataSize)
		:data(data), dataSize(dataSize)
	{
		desc.Usage = D3D11_USAGE_DYNAMIC;
		desc.ByteWidth = dataSize;
		desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;	//상수버퍼로 만들거야.
		desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		desc.MiscFlags = 0;	//뭔진 모르겠는데 일단 0 줌.
		desc.StructureByteStride = 0;	//뭔진 모르겠는데 일단 0 줌.

		HRESULT hr = DEVICE->CreateBuffer(&desc, NULL, &buffer);
		CHECK(hr);
	}

	virtual ~ShaderBuffer()	//virtual붙여줘야지 자식클래스에서 소멸시킬 때 호출이 가능하다.
	{
		SAFE_RELEASE(buffer);
	}

private:
	void MapData(void* data, UINT dataSize)
	{
		D3D11_MAPPED_SUBRESOURCE subResource;
		HRESULT hr = DC->Map
		(
			buffer,
			0,
			D3D11_MAP_WRITE_DISCARD,
			0,
			&subResource
		);

		memcpy(subResource.pData, data, dataSize);

		DC->Unmap(buffer, 0);
	}

	D3D11_BUFFER_DESC desc;
	ID3D11Buffer* buffer = nullptr;
	void* data = nullptr;	//void*는 int형이나 float형 어떤 데이터로든 캐스팅할 수 있다. 
	UINT dataSize = 0;
};
