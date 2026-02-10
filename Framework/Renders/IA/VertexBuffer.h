#pragma once

class VertexBuffer
{
public:
	
	~VertexBuffer();	//생성자 할 거 없어서 안 만듦

	template <typename T>
	void Create(const vector<T>& vertices, const D3D11_USAGE& usage = D3D11_USAGE_DEFAULT);	//1인자 : 바뀔 때 마다 수정하기 싫어서 템플릿 만들어줆.
	
	ID3D11Buffer* GetResource() { return buffer; }
	UINT GetStride() { return stride; }
	UINT GetOffset() { return offset; }
	UINT GetCount() { return count; }

	void SetIA();

private:
	ID3D11Buffer* buffer = nullptr;
	UINT stride = 0;
	UINT offset = 0;
	UINT count = 0;	//정점의 갯수

};

template<typename T>	//템플릿이라 여기 뜬다.
inline void VertexBuffer::Create(const vector<T>& vertices, const D3D11_USAGE & usage)
{
	stride = sizeof(T);
	count = (UINT)vertices.size();	//벡터의 길이가 원소의 갯수라 이렇게 적을 수 있다.

	D3D11_BUFFER_DESC desc;
	ZeroMemory(&desc, sizeof(D3D11_BUFFER_DESC));

	desc.Usage = usage;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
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
	subData.pSysMem = vertices.data();	//배열의 시작 주소 넣어줬었는데, &vertices[0]이거 해도 되고, 벡터니까 vertices.data()해도 된다.
	
	HRESULT hr = DEVICE->CreateBuffer(&desc, &subData, &buffer);
	CHECK(hr);
}
