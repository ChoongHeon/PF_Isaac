#include "Framework.h"
#include "Texture2D.h"
#include <wincodec.h>

using namespace DirectX;

vector<TextureDesc> Textures::descs;

Texture2D::Texture2D(wstring filePath, D3DX11_IMAGE_LOAD_INFO* loadInfo)
	: filePath(filePath)
{
	Textures::Load(this, loadInfo);	//this가 자기자신의 포인터라 가능해.
}

D3D11_TEXTURE2D_DESC Texture2D::ReadPixel(DXGI_FORMAT format, vector<D3DXCOLOR>* pixels)
{
	ID3D11Texture2D* texture;
	srv->GetResource((ID3D11Resource**)&texture);	//srv의 데이터가 texture안에 들어가게 된대. 간단하게 말해서(?) 거꾸로 넣는 작업을 하는거래.
	
	return ReadPixel(texture, format, pixels);
}

D3D11_TEXTURE2D_DESC Texture2D::ReadPixel(ID3D11Texture2D * texture, DXGI_FORMAT format, vector<D3DXCOLOR>* pixels)
{
	D3D11_TEXTURE2D_DESC srcDesc;
	texture->GetDesc(&srcDesc);	//자원을 빼와서 srvDesc에 저장했겠지? 어떤 자원인지는 모르겠네.
	//이런 자원들인가?
	
	D3D11_TEXTURE2D_DESC destDesc;
	ZeroMemory(&destDesc, sizeof(D3D11_TEXTURE2D_DESC));
	destDesc.Width = srcDesc.Width;
	destDesc.Height = srcDesc.Height;
	destDesc.MipLevels = 1;
	destDesc.ArraySize = 1;
	destDesc.Format = format;
	destDesc.SampleDesc = srcDesc.SampleDesc;
	destDesc.Usage = D3D11_USAGE_STAGING;
	destDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
	//오류떠서 바꿈.
	//memcpy(&destDesc, &srcDesc, sizeof(D3D11_TEXTURE2D_DESC));	
	//destDesc.Usage = D3D11_USAGE_STAGING;	//memcpy하고 이런것만 수정하면 돼.
	//destDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;	//접근해야되니까 추가. 읽기만 하나보네.
	
	ID3D11Texture2D* destTexture;
	HRESULT hr = DEVICE->CreateTexture2D(&destDesc, nullptr, &destTexture);	//2인자가 널포인터라는건 픽셀 데이터가 아직 없다는거야.
	CHECK(hr);
	D3DX11LoadTextureFromTexture(DC, texture, nullptr, destTexture);	//2인자의 픽셀정보가 4인자의 픽셀정보로 이동한다.
	//이제 뚜껑을 따서 읽으면 된다. 그걸 어디다가 담아서 읽을건데?
	UINT* colors = new UINT[destDesc.Width * destDesc.Height];
	D3D11_MAPPED_SUBRESOURCE subResource;
	DC->Map(destTexture, 0, D3D11_MAP_READ, 0, &subResource);
	{
		memcpy(colors, subResource.pData, sizeof(UINT) * destDesc.Width * destDesc.Height);	//크기 이해되지?
	}
	DC->Unmap(destTexture, 0);

	for (UINT y = 0; y < destDesc.Height; y++)
	{
		for (UINT x = 0; x < destDesc.Width; x++)
		{
			UINT index = destDesc.Width * y + x;	//WoW. 그림 생각해봐.
			
			float f = 1.0f / 255.0f;	//정규화 시킬려고 만든거야.

			float a = f * (float)((0xFF000000 & colors[index]) >> 24);	//>> 시프트 연산자 한 칸에 4래.
			float r = f * (float)((0x00FF0000 & colors[index]) >> 16);
			float g = f * (float)((0x0000FF00 & colors[index]) >> 8);
			float b = f * (float)((0x000000FF & colors[index]) >> 0);
			//풀고 헤치기 끝.
			pixels->push_back(D3DXCOLOR(r, g, b, a));
		}
	}
	SAFE_DELETE_ARRAY(colors);
	SAFE_RELEASE(destTexture);

	return destDesc;
}

void Texture2D::SaveTexture(wstring filePath, D3D11_TEXTURE2D_DESC srcDesc, vector<D3DXCOLOR>& pixels)
{
	ID3D11Texture2D* texture;
	
	UINT* rawPixels = new UINT[pixels.size()];	//여기에 픽셀 데이터를 넣을게. pixels벡터는 1차원 벡터로 돼있는거야.
	for (UINT i = 0; i < pixels.size(); i++)	//UINT형으로 캐스팅해서 넣은거야.
		rawPixels[i] = pixels[i];

	D3D11_SUBRESOURCE_DATA subData;
	subData.pSysMem = rawPixels;
	subData.SysMemPitch = srcDesc.Width * sizeof(UINT);	//stride와 비슷한 느낌. sizeof(UINT)가 한 픽셀의 바이트 크기 그거 곱하기 가로니까 SysMemPitch가 한 줄의 데이터 크기. 이거 제대로 저장 안하면 픽셀이 밀려서 저장이된다.
	subData.SysMemSlicePitch = srcDesc.Width * srcDesc.Height * sizeof(UINT);	//slicePitch는 3차원 이미지일 때 쓰는거야. 가로 곱하기 세로니까 한 면 당 메모리 크기가 되는거야.

	HRESULT hr = DEVICE->CreateTexture2D(&srcDesc, &subData, &texture);	//이러면 픽셀 데이터가 들어간거야.
	CHECK(hr);

	//bmp png랑 쓰니까 이거 두 개만 갈라서 해보자. bmp, png는  ABGR순서로 자동으로 바꿔준대.
	wstring ext = Path::GetExtension(filePath);	//GetExtension 내가 아는거랑 다른 듯? 난 확장자를 반환해주는걸로 알고 있었는데
	if (ext == L"bmp")
		hr = D3DX11SaveTextureToFile(DC, texture, D3DX11_IFF_BMP, filePath.c_str());
	else if (ext == L"png")
		hr = D3DX11SaveTextureToFile(DC, texture, D3DX11_IFF_PNG, filePath.c_str());
	else
		return;
	CHECK(hr);

	SAFE_DELETE_ARRAY(rawPixels);
}

void Texture2D::SaveTexture(wstring filePath)
{
	const Image* image = desc.image;	//아까 const깨서 const로 다시 만들었다.
	HRESULT hr = SaveToWICFile(*image, WIC_FLAGS_NONE, GUID_ContainerFormatPng, filePath.c_str(), &GUID_WICPixelFormat32bppBGRA); //bpp가 bit per pixel이야. uint 4바이트 x 8(rgba) 이라 32bpp라 한거야.
	CHECK(hr);
}

void Textures::Delete()
{
	for (TextureDesc desc : descs)
	{
		SAFE_DELETE_ARRAY(desc.image->pixels);
		SAFE_DELETE(desc.image);
		SAFE_RELEASE(desc.srv);
	}
}

void Textures::Load(Texture2D * texture, D3DX11_IMAGE_LOAD_INFO* loadInfo)	//여기로 호출할거야.
{
	HRESULT hr;
	TexMetadata metaData;
	wstring ext = Path::GetExtension(texture->filePath);	//확장자 가져오는 거..
	if (ext == L"tga")
	{
		hr = GetMetadataFromTGAFile(texture->filePath.c_str(), metaData);	//메타 데이터를 가져오는거야. tga일 때는 이렇게 가져오는거야.
		CHECK(hr);
	}
	else if (ext == L"dds")
	{
		hr = GetMetadataFromDDSFile(texture->filePath.c_str(), DDS_FLAGS_FORCE_RGB, metaData);
		CHECK(hr);
	}
	else if (ext == L"hdr")
	{
		CHECK(false);	//hdr은 안 쓸거라서..
	}
	else	//wic파일들 처리
	{
		hr = GetMetadataFromWICFile(texture->filePath.c_str(), DDS_FLAGS_FORCE_RGB, metaData);
		CHECK(hr);
	}

	UINT width = metaData.width;
	UINT height = metaData.height;

	if (loadInfo != nullptr)	//loadInfo에 크기 넣어서 2의 승수로 사진 크기 바꿀꺼야.
	{
		width = loadInfo->Width;
		height = loadInfo->Height;

		metaData.width = loadInfo->Width;
		metaData.height = loadInfo->Height;
	}

	TextureDesc desc;
	desc.filePath = texture->filePath;
	desc.width = width;
	desc.height = height;
	
	TextureDesc exist;	//만약 불러온 이미지가 2개 이상인데, 그 중에 같은 이미지가 있을 수도 있잖아? 그 때마다 새롭게 desc. 정의하면 좀 그렇잖아. 그러니 만약 같다면 복사하는걸 만들어주자.
	bool bExist = false;
	for (TextureDesc temp : descs)
	{
		if (desc == temp)	//정의가 안되있어서 오류가 나있다.(bool operator이거), desc는 이미 정의한거, temp는 새로들어온거, 그래서 새로들어온게 이미들어온거랑 같다면~ 인듯? 아니 새로 들어온게 아니지. 왜? temp에다가 descs를 넣었는데, 이 descs가 desc로 만들어진거잖아.
		{
			bExist = true;
			exist = temp;

			break;
		}
	}

	if (bExist == true)
	{
		texture->metaData = exist.metaData;	//이미 가지고 있는 정보를 그대로 쓰겠다 이거인듯.
		texture->srv = exist.srv;
	}
	else	//중복되는게 없다면 srv를 새로 만들거야.
	{
		ScratchImage image;	//메모리를 관리해주는 헬퍼클래스. 멤버들이 동적할당 되어 있는데, public에 이미 동적할당 해제하는게 있다. 그래서 헬퍼클래스라고 부름.

		if (ext == L"tga")
		{
			hr = LoadFromTGAFile(texture->filePath.c_str(), &metaData, image);
			CHECK(hr);	//만약에 에러 걸리면 80%는 경로문제.
		}
		else if (ext == L"dds")
		{
			hr = LoadFromDDSFile(texture->filePath.c_str(), DDS_FLAGS_NONE, &metaData, image);
			CHECK(hr);
		}
		else if (ext == L"hdr")
		{
			CHECK(false);
		}
		else
		{
			hr = LoadFromWICFile(texture->filePath.c_str(), WIC_FLAGS_NONE, &metaData, image);
			CHECK(hr);
		}

		ID3D11ShaderResourceView* srv = nullptr;
		hr = CreateShaderResourceView	//3번째 방법.
		(
			DEVICE,
			image.GetImages(),	//복수형인 이유 : gif파일은 사진이 여러개여서(?)
			image.GetImageCount(),
			metaData,
			&srv
		);
		CHECK(hr);

		desc.srv = srv;
		desc.metaData = metaData;

		//scratch가 픽셀에 대한 정보를 가지고 있는거야.
		Image* temp = const_cast<Image*>(image.GetImage(0, 0, 0));	//scratch이미지야. const_cast<Image*>이거 const깨는건데 막 깨면안돼.
		desc.image = new Image();	//공간을 마련하고 넣게. struct안에 쓰기만 하면 공간 할당 안됨
		memcpy(desc.image, temp, sizeof(Image));	//얕은복사 했음. 이미지 안에 uint8_t pixels를 넣는게 목적인데 주소만 넣어진다(?) 이걸 위한게 필요함
		desc.image->pixels = new uint8_t[image.GetPixelsSize()];	//코드블록 끝나면 끝난다?
		memcpy(desc.image->pixels, temp->pixels, sizeof(uint8_t) * image.GetPixelsSize());

		texture->srv = srv;
		texture->metaData = metaData;
		texture->desc = desc;

		descs.push_back(desc);
	}
}
