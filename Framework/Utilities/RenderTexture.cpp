#include "Framework.h"
#include "RenderTexture.h"

RenderTexture::RenderTexture()
{
	
}

RenderTexture::~RenderTexture()
{
	SAFE_RELEASE(texture);
	SAFE_RELEASE(rtv);
	SAFE_RELEASE(srv);
}

void RenderTexture::Init()
{
	D3D11_TEXTURE2D_DESC textureDesc;
	D3D11_RENDER_TARGET_VIEW_DESC rtvDesc;
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
	HRESULT hr;

	ZeroMemory(&textureDesc, sizeof(D3D11_TEXTURE2D_DESC));
	ZeroMemory(&rtvDesc, sizeof(D3D11_RENDER_TARGET_VIEW_DESC));
	ZeroMemory(&srvDesc, sizeof(D3D11_SHADER_RESOURCE_VIEW_DESC));

	textureDesc.Width = WinMaxWidth;
	textureDesc.Height = WinMaxHeight;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.SampleDesc.Quality = 0;
	textureDesc.MiscFlags = 0;
	textureDesc.Usage = D3D11_USAGE_DEFAULT;
	textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;	//어떤 용도로 쓰는지 물어보는거잖아~. D3D11_BIND_VERTEX_BUFFER 이런거 했었잖아. srv도 하고 rtv로 할거라 엮어줬다.
	
	hr = DEVICE->CreateTexture2D(&textureDesc, nullptr, &texture);	//2인자 : 지금 픽셀 아무것도 없으니 널포인트 넣음. 쉐이더가 있어서 map할 필요가 없다. 쉐이더 역할이 이거구나.
	CHECK(hr);

	rtvDesc.Format = textureDesc.Format;
	rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
	rtvDesc.Texture2D.MipSlice = 0;	//이런건 몰라도 돼. 없으면 오류나서 넣어주는겨.

	hr = DEVICE->CreateRenderTargetView(texture, &rtvDesc, &rtv);
	CHECK(hr);

	srvDesc.Format = textureDesc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;

	hr = DEVICE->CreateShaderResourceView(texture, &srvDesc, &srv);
	CHECK(hr);
}

void RenderTexture::RenderToTexture()
{
	//Graphics::Get()->InitViewport();
	DC->OMSetRenderTargets(1, &rtv, nullptr);
	DC->ClearRenderTargetView(rtv, clearColor);
}

void RenderTexture::SaveTexture(const wstring & path)
{
	HRESULT hr = D3DX11SaveTextureToFile
	(
		DC,
		texture,
		D3DX11_IFF_PNG,	//PNG로 저장할게.
		path.c_str()
	);
}
