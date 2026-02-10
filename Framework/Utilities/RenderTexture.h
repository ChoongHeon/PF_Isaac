#pragma once

class RenderTexture
{
public:
	RenderTexture();
	~RenderTexture();

	void Init();
	void RenderToTexture();
	ID3D11ShaderResourceView* GetSRV() { return srv; }
	void SaveTexture(const wstring& path);	//스크린샷. 1인자 : 저장할 경로

private:
	ID3D11Texture2D* texture = nullptr;
	ID3D11RenderTargetView* rtv = nullptr;
	ID3D11ShaderResourceView* srv = nullptr;

	Color clearColor = Color(163.0f / 255.0f, 204.0f / 255.0f, 163.0f / 255.0f, 1.0f);
};