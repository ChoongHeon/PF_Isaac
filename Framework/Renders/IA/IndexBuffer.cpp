#include "Framework.h"
#include "IndexBuffer.h"

IndexBuffer::~IndexBuffer()
{
}

void IndexBuffer::Create(const vector<UINT>& indices, const D3D11_USAGE & usage)
{
	stride = sizeof(UINT);
	count = (UINT)indices.size();	//벡터의 길이가 원소의 갯수라 이렇게 적을 수 있다.

	D3D11_BUFFER_DESC desc;
	ZeroMemory(&desc, sizeof(D3D11_BUFFER_DESC));

	desc.Usage = usage;
	desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	desc.ByteWidth = stride * count;	//이거 바로 생각이 가능하다고?

	switch (usage)
	{
	case D3D11_USAGE_DEFAULT:
		break;
	case D3D11_USAGE_IMMUTABLE:
		break;
	case D3D11_USAGE_DYNAMIC:
		desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;	//cpu에서 쓸 수 있어서 이거 추가한다.
		break;
	case D3D11_USAGE_STAGING:
		desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;	//비트 연산자로 쓰는거 읽는거 둘 다 엮은거야. 
		break;
	default:
		break;
	}

	D3D11_SUBRESOURCE_DATA subData;
	ZeroMemory(&subData, sizeof(D3D11_SUBRESOURCE_DATA));
	subData.pSysMem = indices.data();	//배열의 시작 주소 넣어줬었는데, &vertices[0]이거 해도 되고, 벡터니까 vertices.data()해도 된다.

	HRESULT hr = DEVICE->CreateBuffer(&desc, &subData, &buffer);
	CHECK(hr);
}

void IndexBuffer::SetIA()
{
	DC->IASetIndexBuffer(buffer, DXGI_FORMAT_R32_UINT, 0);
}
